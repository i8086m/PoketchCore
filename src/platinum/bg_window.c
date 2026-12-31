#include "platinum/bg_window.h"

#include "nitro/nitro.h"
#include <string.h>


#include "platinum/gx_layers.h"
#include "platinum/heap.h"
#include "platinum/math_util.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/gx/gx_load.h"
#include "nitro/memory.h"
#include "nitro/uncompress.h"

static uint8_t ConvertToGxBgScreenSize(uint8_t bgScreenSize, uint8_t bgType);

static void GetBgScreenTileDimensions(uint8_t bgScreenSize, uint8_t *outXTiles, uint8_t *outYTiles);

static void UpdateBgOffsetWithVal(Background *bg, enum BgOffsetUpdateOp op, int val);

static void CopyOrDecompressData(const void *src, void *dest, uint32_t size);

static void LoadBgVRAMScr(uint8_t bgLayer, void *src, uint32_t offset, uint32_t size);

static void LoadBgVRAMChar(uint8_t bgLayer, void *src, uint32_t offset, uint32_t size);

static uint16_t CalcTilemapIndexFromCoords(uint8_t x, uint8_t y, uint8_t bgScreenSize);

static void CopyToBgTilemapRectText(Background *bg, uint8_t destX, uint8_t destY, uint8_t destWidth, uint8_t destHeight, uint16_t *src, uint8_t srcX, uint8_t srcY, uint8_t srcWidth, uint8_t srcHeight,
                                    uint8_t mode);

static void FillBgTilemapRectText(Background *bg, uint16_t fillVal, uint8_t x, uint8_t y, uint8_t width, uint8_t height, uint8_t palette);

static void Copy4bppTo8bpp(const uint8_t *src, uint32_t size, uint8_t *dest, uint8_t palette);

static void *Convert4bppTo8bpp(const uint8_t *src, uint32_t size, uint8_t palette);

static void CopyWindowToVramText(Window *window);

static void PutWindowToTilemapText(Window *window);

BgConfig *BgConfig_New() {
    BgConfig *bgConfig = Heap_Alloc(sizeof(BgConfig));

    memset(bgConfig, 0, sizeof(BgConfig));

    bgConfig->scrollScheduled = 0;
    bgConfig->bufferTransferScheduled = 0;

    return bgConfig;
}


void Bg_InitFromTemplate(BgConfig *bgConfig, uint8_t bgLayer, const BgTemplate *bgTemplate, uint8_t bgType) {
    uint8_t screenSize = ConvertToGxBgScreenSize(bgTemplate->screenSize, bgType);

    switch (bgLayer) {
        case BG_LAYER_SUB_0:
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 1);
            G2S_SetBG0Control(screenSize, bgTemplate->colorMode, bgTemplate->screenBase, bgTemplate->charBase, bgTemplate->bgExtPltt);
            G2S_SetBG0Priority(bgTemplate->priority);
            G2S_BG0Mosaic(bgTemplate->mosaic);
            break;

        case BG_LAYER_SUB_1:
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 1);
            G2S_SetBG1Control(screenSize, bgTemplate->colorMode, bgTemplate->screenBase, bgTemplate->charBase, bgTemplate->bgExtPltt);
            G2S_SetBG1Priority(bgTemplate->priority);
            G2S_BG1Mosaic(bgTemplate->mosaic);
            break;

        case BG_LAYER_SUB_2:
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 1);
            G2S_SetBG2ControlText(screenSize, bgTemplate->colorMode, bgTemplate->screenBase, bgTemplate->charBase);
            G2S_SetBG2Priority(bgTemplate->priority);
            G2S_BG2Mosaic(bgTemplate->mosaic);
            break;

        case BG_LAYER_SUB_3:
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, 1);
            G2S_SetBG3ControlText(screenSize, bgTemplate->colorMode, bgTemplate->screenBase, bgTemplate->charBase);
            G2S_SetBG3Priority(bgTemplate->priority);
            G2S_BG3Mosaic(bgTemplate->mosaic);
            break;
    }

    bgConfig->bgs[bgLayer].rotation = 0;
    bgConfig->bgs[bgLayer].xScale = 1.0f;
    bgConfig->bgs[bgLayer].yScale = 1.0f;
    bgConfig->bgs[bgLayer].xCenter = 0;
    bgConfig->bgs[bgLayer].yCenter = 0;

    if (bgTemplate->bufferSize) {
        bgConfig->bgs[bgLayer].tilemapBuffer = Heap_Alloc(bgTemplate->bufferSize);

        MI_CpuFill16(bgConfig->bgs[bgLayer].tilemapBuffer, 0, bgTemplate->bufferSize);

        bgConfig->bgs[bgLayer].bufferSize = bgTemplate->bufferSize;
        bgConfig->bgs[bgLayer].baseTile = bgTemplate->baseTile;
    } else {
        bgConfig->bgs[bgLayer].tilemapBuffer = nullptr;
        bgConfig->bgs[bgLayer].bufferSize = 0;
        bgConfig->bgs[bgLayer].baseTile = 0;
    }

    bgConfig->bgs[bgLayer].screenSize = bgTemplate->screenSize;
    bgConfig->bgs[bgLayer].colorMode = bgTemplate->colorMode;

    if (bgTemplate->colorMode == GX_BG_COLORMODE_16) {
        bgConfig->bgs[bgLayer].tileSize = TILE_SIZE_4BPP;
    } else {
        bgConfig->bgs[bgLayer].tileSize = TILE_SIZE_8BPP;
    }

    Bg_SetOffset(bgConfig, bgLayer, 0, bgTemplate->x);
    Bg_SetOffset(bgConfig, bgLayer, 3, bgTemplate->y);
}

static uint8_t ConvertToGxBgScreenSize(uint8_t bgScreenSize, uint8_t bgType) {
    if (bgScreenSize == BG_SCREEN_SIZE_256x256) {
        return GX_BG_SCRSIZE_TEXT_256x256;
    }

    if (bgScreenSize == BG_SCREEN_SIZE_256x512) {
        return GX_BG_SCRSIZE_TEXT_256x512;
    }

    if (bgScreenSize == BG_SCREEN_SIZE_512x256) {
        return GX_BG_SCRSIZE_TEXT_512x256;
    }

    if (bgScreenSize == BG_SCREEN_SIZE_512x512) {
        return GX_BG_SCRSIZE_TEXT_512x512;
    }

    return BG_SCREEN_SIZE_128x128;
}

static void GetBgScreenTileDimensions(uint8_t bgScreenSize, uint8_t *outXTiles, uint8_t *outYTiles) {
    switch (bgScreenSize) {
        case BG_SCREEN_SIZE_128x128:
            *outXTiles = 16;
            *outYTiles = 16;
            return;

        case BG_SCREEN_SIZE_256x256:
            *outXTiles = 32;
            *outYTiles = 32;
            return;

        case BG_SCREEN_SIZE_256x512:
            *outXTiles = 32;
            *outYTiles = 64;
            return;

        case BG_SCREEN_SIZE_512x256:
            *outXTiles = 64;
            *outYTiles = 32;
            return;

        case BG_SCREEN_SIZE_512x512:
            *outXTiles = 64;
            *outYTiles = 64;
            return;

        case BG_SCREEN_SIZE_1024x1024:
            *outXTiles = 128;
            *outYTiles = 128;
            return;
    }
}

void Bg_FreeTilemapBuffer(BgConfig *bgConfig, uint8_t bgLayer) {
    if (bgConfig->bgs[bgLayer].tilemapBuffer == nullptr) {
        return;
    }

    Heap_Free(bgConfig->bgs[bgLayer].tilemapBuffer);
    bgConfig->bgs[bgLayer].tilemapBuffer = nullptr;
}

void Bg_SetOffset(BgConfig *bgConfig, uint8_t bgLayer, uint8_t bgOffsetUpdateOp, int val) {
    UpdateBgOffsetWithVal(&bgConfig->bgs[bgLayer], bgOffsetUpdateOp, val);

    int hOffset = bgConfig->bgs[bgLayer].xOffset;
    int vOffset = bgConfig->bgs[bgLayer].yOffset;

    switch (bgLayer) {
        case BG_LAYER_SUB_0:
            G2S_SetBG0Offset(hOffset, vOffset);
            return;

        case BG_LAYER_SUB_1:
            G2S_SetBG1Offset(hOffset, vOffset);
            return;

        case BG_LAYER_SUB_2:
            G2S_SetBG2Offset(hOffset, vOffset);
            return;

        case BG_LAYER_SUB_3:
            G2S_SetBG3Offset(hOffset, vOffset);
            return;
    }
}

static void UpdateBgOffsetWithVal(Background *bg, enum BgOffsetUpdateOp op, int val) {
    switch (op) {
        case BG_OFFSET_UPDATE_SET_X:
            bg->xOffset = val;
            break;

        case BG_OFFSET_UPDATE_ADD_X:
            bg->xOffset += val;
            break;

        case BG_OFFSET_UPDATE_SUB_X:
            bg->xOffset -= val;
            break;

        case BG_OFFSET_UPDATE_SET_Y:
            bg->yOffset = val;
            break;

        case BG_OFFSET_UPDATE_ADD_Y:
            bg->yOffset += val;
            break;

        case BG_OFFSET_UPDATE_SUB_Y:
            bg->yOffset -= val;
            break;
    }
}

static void CopyOrDecompressData(const void *src, void *dest, uint32_t size) {
    if (size == 0) {
        MI_UncompressLZ8(src, dest);
        return;
    }

    MI_CpuCopy16(src, dest, size);
}

void Bg_CopyTilemapBufferToVRAM(BgConfig *bgConfig, uint8_t bgLayer) {
    Bg_CopyTilemapBufferRangeToVRAM(bgConfig, bgLayer, bgConfig->bgs[bgLayer].tilemapBuffer, bgConfig->bgs[bgLayer].bufferSize,
                                    bgConfig->bgs[bgLayer].baseTile);
}

void Bg_CopyTilemapBufferRangeToVRAM(BgConfig *bgConfig, uint8_t bgLayer, void *src, uint32_t size, uint32_t offset) {
    if (size == 0) {
        void *buf = bgConfig->bgs[bgLayer].tilemapBuffer;
        if (buf != nullptr) {
            CopyOrDecompressData(src, buf, size);
            LoadBgVRAMScr(bgLayer, buf, bgConfig->bgs[bgLayer].baseTile * 2, bgConfig->bgs[bgLayer].bufferSize);

            return;
        }

        uint32_t decompressedSize = MI_GetUncompressedSize(src);
        void *tmp = Heap_Alloc(decompressedSize);

        CopyOrDecompressData(src, tmp, size);
        LoadBgVRAMScr(bgLayer, tmp, offset * 2, decompressedSize);
        Heap_Free(tmp);

        return;
    }

    LoadBgVRAMScr(bgLayer, src, offset * 2, size);
}

static void LoadBgVRAMScr(uint8_t bgLayer, void *src, uint32_t offset, uint32_t size) {
    switch (bgLayer) {
        case BG_LAYER_SUB_0:
            GXS_LoadBG0Scr(src, offset, size);
            return;

        case BG_LAYER_SUB_1:
            GXS_LoadBG1Scr(src, offset, size);
            return;

        case BG_LAYER_SUB_2:
            GXS_LoadBG2Scr(src, offset, size);
            return;

        case BG_LAYER_SUB_3:
            GXS_LoadBG3Scr(src, offset, size);
            return;
    }
}

void Bg_LoadTilemapBuffer(BgConfig *bgConfig, uint8_t bgLayer, void *src, uint32_t size) {
    CopyOrDecompressData(src, bgConfig->bgs[bgLayer].tilemapBuffer, size);
}

void Bg_LoadTiles(BgConfig *bgConfig, uint8_t bgLayer, void *src, uint32_t size, uint32_t tileStart) {
    if (bgConfig->bgs[bgLayer].colorMode == GX_BG_COLORMODE_16) {
        Bg_LoadTilesToVRAM(bgConfig, bgLayer, src, size, tileStart * TILE_SIZE_4BPP);
    } else {
        Bg_LoadTilesToVRAM(bgConfig, bgLayer, src, size, tileStart * TILE_SIZE_8BPP);
    }
}

void Bg_LoadTilesToVRAM(BgConfig *bgConfig, uint8_t bgLayer, void *src, uint32_t size, uint32_t offset) {
    if (size == 0) {
        uint32_t decompressedSize = MI_GetUncompressedSize(src);
        void *tmp = Heap_Alloc(decompressedSize);

        CopyOrDecompressData(src, tmp, size);
        LoadBgVRAMChar(bgLayer, tmp, offset, decompressedSize);
        Heap_Free(tmp);

        return;
    }

    LoadBgVRAMChar(bgLayer, src, offset, size);
}

static void LoadBgVRAMChar(uint8_t bgLayer, void *src, uint32_t offset, uint32_t size) {
    switch (bgLayer) {
        case BG_LAYER_SUB_0:
            GXS_LoadBG0Char(src, offset, size);
            return;

        case BG_LAYER_SUB_1:
            GXS_LoadBG1Char(src, offset, size);
            return;

        case BG_LAYER_SUB_2:
            GXS_LoadBG2Char(src, offset, size);
            return;

        case BG_LAYER_SUB_3:
            GXS_LoadBG3Char(src, offset, size);
            return;
    }
}

void Bg_FillTilesRange(BgConfig *bgConfig, uint32_t bgLayer, uint32_t fillVal, uint32_t numTiles, uint32_t offset) {
    uint32_t size = numTiles * bgConfig->bgs[bgLayer].tileSize;
    uint32_t *buf = Heap_Alloc(size);

    if (bgConfig->bgs[bgLayer].tileSize == TILE_SIZE_4BPP) {
        fillVal = (fillVal << 12) | (fillVal << 8) | (fillVal << 4) | fillVal;
        fillVal |= (fillVal << 16);
    } else {
        fillVal = (fillVal << 24) | (fillVal << 16) | (fillVal << 8) | fillVal;
    }

    MI_CpuFill32(buf, fillVal, size);
    LoadBgVRAMChar(bgLayer, buf, offset * bgConfig->bgs[bgLayer].tileSize, size);
    Heap_Free(buf);
}

static uint16_t CalcTilemapIndexFromCoords(uint8_t x, uint8_t y, uint8_t bgScreenSize) {
    uint16_t ret;

    switch (bgScreenSize) {
        case BG_SCREEN_SIZE_128x128:
            ret = y * 16 + x;
            break;

        case BG_SCREEN_SIZE_256x256:
        case BG_SCREEN_SIZE_256x512:
            ret = y * 32 + x;
            break;

        case BG_SCREEN_SIZE_512x256:
            ret = ((x >> 5) * 32 + y) * 32 + (x & 0x1F);
            break;

        case BG_SCREEN_SIZE_512x512:
            ret = (x >> 5) + (y >> 5) * 2;
            ret *= 1024;
            ret += (y & 0x1F) * 32 + (x & 0x1F);
            break;

        case BG_SCREEN_SIZE_1024x1024:
            ret = 0;
    }

    return ret;
}

static uint16_t CalcTilemapIndexFromCoordsWidthHeight(uint8_t x, uint8_t y, uint8_t width, uint8_t height) {
    uint8_t coordType = 0;
    uint16_t tilemapIndex = 0;
    int16_t adjustedWidth = width - 32;
    int16_t adjustedHeight = height - 32;

    if (x / 32) {
        coordType += 1;
    }

    if (y / 32) {
        coordType += 2;
    }

    switch (coordType) {
        case 0:
            if (adjustedWidth >= 0) {
                tilemapIndex += y * 32 + x;
            } else {
                tilemapIndex += y * width + x;
            }
            break;

        case 1:
            if (adjustedHeight >= 0) {
                tilemapIndex += 1024;
            } else {
                tilemapIndex += 32 * height;
            }

            tilemapIndex += y * adjustedWidth + (x & 0x1F);
            break;

        case 2:
            tilemapIndex += width * 32;

            if (adjustedWidth >= 0) {
                tilemapIndex += (y & 0x1F) * 32 + x;
            } else {
                tilemapIndex += (y & 0x1F) * width + x;
            }
            break;

        case 3:
            tilemapIndex += width * 32 + adjustedHeight * 32;
            tilemapIndex += (y & 0x1F) * adjustedWidth + (x & 0x1F);
            break;
    }

    return tilemapIndex;
}

void Bg_LoadToTilemapRect(BgConfig *bgConfig, uint8_t bgLayer, const void *src, uint8_t destX, uint8_t destY, uint8_t destWidth, uint8_t destHeight) {
    Bg_CopyToTilemapRect(bgConfig, bgLayer, destX, destY, destWidth, destHeight, src, 0, 0, destWidth, destHeight);
}

void Bg_CopyToTilemapRect(BgConfig *bgConfig, uint8_t bgLayer, uint8_t destX, uint8_t destY, uint8_t destWidth, uint8_t destHeight, const void *src, uint8_t srcX, uint8_t srcY, uint8_t srcWidth,
                          uint8_t srcHeight) {
    CopyToBgTilemapRectText(&bgConfig->bgs[bgLayer], destX, destY, destWidth, destHeight, (uint16_t *) src, srcX, srcY, srcWidth, srcHeight,
                                TILEMAP_COPY_SRC_FLAT);
}

static void CopyToBgTilemapRectText(Background *bg, uint8_t destX, uint8_t destY, uint8_t destWidth, uint8_t destHeight, uint16_t *src, uint8_t srcX, uint8_t srcY, uint8_t srcWidth, uint8_t srcHeight,
                                    uint8_t mode) {
    uint16_t *dest = bg->tilemapBuffer;
    if (dest == nullptr) {
        return;
    }

    uint8_t widthTiles, heightTiles;
    GetBgScreenTileDimensions(bg->screenSize, &widthTiles, &heightTiles);

    uint8_t i, j;
    if (mode == TILEMAP_COPY_SRC_FLAT) {
        for (i = 0; i < destHeight; i++) {
            if (destY + i >= heightTiles || srcY + i >= srcHeight) {
                break;
            }

            for (j = 0; j < destWidth; j++) {
                if (destX + j >= widthTiles || srcX + j >= srcWidth) {
                    break;
                }

                dest[CalcTilemapIndexFromCoords(destX + j, destY + i, bg->screenSize)] = src[(srcY + i) * srcWidth + srcX + j];
            }
        }
    } else {
        for (i = 0; i < destHeight; i++) {
            if (destY + i >= heightTiles || srcY + i >= srcHeight) {
                break;
            }

            for (j = 0; j < destWidth; j++) {
                if (destX + j >= widthTiles || srcX + j >= srcWidth) {
                    break;
                }

                dest[CalcTilemapIndexFromCoords(destX + j, destY + i, bg->screenSize)] = src[CalcTilemapIndexFromCoordsWidthHeight(
                    srcX + j, srcY + i, srcWidth, srcHeight)];
            }
        }
    }
}

void Bg_FillTilemapRect(BgConfig *bgConfig, uint8_t bgLayer, uint16_t fillVal, uint8_t x, uint8_t y, uint8_t width, uint8_t height, uint8_t palette) {
    FillBgTilemapRectText(&bgConfig->bgs[bgLayer], fillVal, x, y, width, height, palette);
}

static void FillBgTilemapRectText(Background *bg, uint16_t fillVal, uint8_t x, uint8_t y, uint8_t width, uint8_t height, uint8_t palette) {
    uint16_t *dest = bg->tilemapBuffer;
    if (dest == nullptr) {
        return;
    }

    uint8_t widthTiles, heightTiles;
    GetBgScreenTileDimensions(bg->screenSize, &widthTiles, &heightTiles);

    for (uint8_t i = y; i < y + height; i++) {
        if (i >= heightTiles) {
            break;
        }

        for (uint8_t j = x; j < x + width; j++) {
            if (j >= widthTiles) {
                break;
            }

            uint16_t idx = CalcTilemapIndexFromCoords(j, i, bg->screenSize);
            if (palette == TILEMAP_FILL_VAL_INCLUDES_PALETTE) {
                dest[idx] = fillVal;
            } else if (palette == TILEMAP_FILL_VAL_KEEP_PALETTE) {
                dest[idx] = (dest[idx] & 0xF000) + fillVal;
            } else {
                dest[idx] = (palette << 12) + fillVal;
            }
        }
    }
}

void Bg_FillTilemap(BgConfig *bgConfig, uint8_t bgLayer, uint16_t fillVal) {
    if (bgConfig->bgs[bgLayer].tilemapBuffer == nullptr) {
        return;
    }

    MI_CpuFill16(bgConfig->bgs[bgLayer].tilemapBuffer, fillVal, bgConfig->bgs[bgLayer].bufferSize);
    Bg_CopyTilemapBufferToVRAM(bgConfig, bgLayer);
}

static void Copy4bppTo8bpp(const uint8_t *src, uint32_t size, uint8_t *dest, uint8_t palette) {
    palette <<= 4;

    for (uint32_t i = 0; i < size; i++) {
        dest[i * 2] = src[i] & 0xf;
        if (dest[i * 2] != 0) {
            dest[i * 2] += palette;
        }

        dest[i * 2 + 1] = (src[i] >> 4) & 0xf;
        if (dest[i * 2 + 1] != 0) {
            dest[i * 2 + 1] += palette;
        }
    }
}

static void *Convert4bppTo8bpp(const uint8_t *src, uint32_t size, uint8_t palette) {
    void *dest = Heap_Alloc(size * 2);
    Copy4bppTo8bpp(src, size, dest, palette);

    return dest;
}

void *Bg_GetTilemapBuffer(BgConfig *bgConfig, uint8_t bgLayer) {
    return bgConfig->bgs[bgLayer].tilemapBuffer;
}

#define CalcPixelAddressFromBlit4bpp(ptr, x, y, width) ((uint8_t *)((ptr) + (((x) >> 1) & 3) + (((x) << 2) & 0x3FE0) + ((((y) << 2) & 0x3FE0) * (width)) + (((uint32_t)(((y) << 2) & 0x1C)))))
#define CalcPixelAddressFromBlit8bpp(ptr, x, y, width) ((uint8_t *)((ptr) + ((x) & 7) + (((x) << 3) & 0x7FC0) + ((((y) << 3) & 0x7FC0) * (width)) + (((uint32_t)(((y) << 3) & 0x38)))))
#define ConvertPixelsToTiles(x)                        (((x) + ((x) & 7)) >> 3)

void Bitmap_FillRect4bpp(const Bitmap *bitmap, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t fillVal) {
    int xEnd = x + width;
    if (xEnd > bitmap->width) {
        xEnd = bitmap->width;
    }

    int yEnd = y + height;
    if (yEnd > bitmap->height) {
        yEnd = bitmap->height;
    }

    int blitWidth = ConvertPixelsToTiles(bitmap->width);

    for (int i = y; i < yEnd; i++) {
        for (int j = x; j < xEnd; j++) {
            uint8_t *pixels = CalcPixelAddressFromBlit4bpp(bitmap->pixels, j, i, blitWidth);

            if (j & 1) {
                *pixels &= 0xF;
                *pixels |= (fillVal << 4);
            } else {
                *pixels &= 0xF0;
                *pixels |= fillVal;
            }
        }
    }
}

void Bitmap_FillRect8bpp(const Bitmap *bitmap, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t fillVal) {
    int xEnd = x + width;
    if (xEnd > bitmap->width) {
        xEnd = bitmap->width;
    }

    int yEnd = y + height;
    if (yEnd > bitmap->height) {
        yEnd = bitmap->height;
    }

    int blitWidth = ConvertPixelsToTiles(bitmap->width);

    for (int i = y; i < yEnd; i++) {
        for (int j = x; j < xEnd; j++) {
            uint8_t *pixels = CalcPixelAddressFromBlit8bpp(bitmap->pixels, j, i, blitWidth);
            *pixels = fillVal;
        }
    }
}

Window *Window_New(uint8_t numWindows) {
    Window *windows = Heap_Alloc(sizeof(Window) * numWindows);

    for (uint16_t i = 0; i < numWindows; i++) {
        Window_Init(&windows[i]);
    }

    return windows;
}

void Window_Init(Window *window) {
    window->bgConfig = nullptr;
    window->bgLayer = 0xFF;
    window->tilemapLeft = 0;
    window->tilemapTop = 0;
    window->width = 0;
    window->height = 0;
    window->palette = 0;
    window->baseTile = 0;
    window->pixels = nullptr;
    window->colorMode = BG_COLOR_MODE_4BPP;
}

void Window_Add(BgConfig *bgConfig, Window *window, uint8_t bgLayer, uint8_t tilemapLeft, uint8_t tilemapTop, uint8_t width, uint8_t height, uint8_t palette, uint16_t baseTile) {
    if (bgConfig->bgs[bgLayer].tilemapBuffer == nullptr) {
        return;
    }

    uint32_t size = width * height * bgConfig->bgs[bgLayer].tileSize;
    void *pixels = Heap_Alloc(size);

    if (pixels == nullptr) {
        return;
    }

    window->bgConfig = bgConfig;
    window->bgLayer = bgLayer;
    window->tilemapLeft = tilemapLeft;
    window->tilemapTop = tilemapTop;
    window->width = width;
    window->height = height;
    window->palette = palette;
    window->baseTile = baseTile;
    window->pixels = pixels;
    window->colorMode = (bgConfig->bgs[bgLayer].colorMode == GX_BG_COLORMODE_16) ? BG_COLOR_MODE_4BPP : BG_COLOR_MODE_8BPP;
}

void Window_AddFromTemplate(BgConfig *bgConfig, Window *window, const WindowTemplate *template) {
    Window_Add(bgConfig, window, template->bgLayer, template->tilemapLeft, template->tilemapTop, template->width, template->height, template->palette,
               template->baseTile);
}

void Window_Remove(Window *window) {
    Heap_Free(window->pixels);

    window->bgConfig = nullptr;
    window->bgLayer = 0xFF;
    window->tilemapLeft = 0;
    window->tilemapTop = 0;
    window->width = 0;
    window->height = 0;
    window->palette = 0;
    window->baseTile = 0;
    window->pixels = nullptr;
}

typedef void (*WindowFunc)(Window *);


static const uint8_t sScreenSizeToTilemapWidth[] = {
    [BG_SCREEN_SIZE_128x128] = 0x10, [BG_SCREEN_SIZE_256x256] = 0x20, [BG_SCREEN_SIZE_256x512] = 0x20, [BG_SCREEN_SIZE_512x256] = 0x20,
    [BG_SCREEN_SIZE_512x512] = 0x20, [BG_SCREEN_SIZE_1024x1024] = 0x20,
};

void Window_CopyToVRAM(Window *window) {
    GF_ASSERT(window != nullptr);
    GF_ASSERT(window->bgConfig != nullptr);
    GF_ASSERT(window->bgLayer < BG_LAYER_MAX);
    CopyWindowToVramText(window);
}

void Window_PutToTilemap(Window *window) {
    PutWindowToTilemapText(window);
}

static void PutWindowToTilemapText(Window *window) {
    uint16_t *tilemap = window->bgConfig->bgs[window->bgLayer].tilemapBuffer;

    if (tilemap == nullptr) {
        return;
    }

    uint32_t tile = window->baseTile;
    uint32_t tilemapRight = window->tilemapLeft + window->width;
    uint32_t tilemapBottom = window->tilemapTop + window->height;

    for (uint32_t y = window->tilemapTop; y < tilemapBottom; y++) {
        for (uint32_t x = window->tilemapLeft; x < tilemapRight; x++) {
            uint32_t tilemapWidth = 32;
            uint32_t idx = ((y & 0x20) * 32) + ((x & 0x20) * 32) + ((y & 0x1F) * tilemapWidth) + (x & 0x1F);
            tilemap[idx] = tile | (window->palette << 12);
            tile++;
        }
    }
}

static void CopyWindowToVramText(Window *window) {
    PutWindowToTilemapText(window);
    Window_LoadTiles(window);
    Bg_CopyTilemapBufferRangeToVRAM(window->bgConfig, window->bgLayer, window->bgConfig->bgs[window->bgLayer].tilemapBuffer,
                                    window->bgConfig->bgs[window->bgLayer].bufferSize, window->bgConfig->bgs[window->bgLayer].baseTile);
}

void Window_LoadTiles(Window *window) {
    uint32_t size = window->width * window->height * window->bgConfig->bgs[window->bgLayer].tileSize;
    Bg_LoadTiles(window->bgConfig, window->bgLayer, window->pixels, size, window->baseTile);
}

void Window_FillTilemap(Window *window, uint8_t val) {
    if (window->bgConfig->bgs[window->bgLayer].tileSize == TILE_SIZE_4BPP) {
        val = (val << 4) | val;
    }

    uint32_t fill = (val << 24) | (val << 16) | (val << 8) | val;
    uint32_t size = window->bgConfig->bgs[window->bgLayer].tileSize * window->width * window->height;

    MI_CpuFill32(window->pixels, fill, size);
}

void Window_FillRectWithColor(Window *window, uint8_t color, uint16_t x, uint16_t y, uint16_t width, uint16_t height) {
    Bitmap bmp;

    bmp.pixels = window->pixels;
    bmp.width = window->width * 8;
    bmp.height = window->height * 8;

    if (window->bgConfig->bgs[window->bgLayer].colorMode == GX_BG_COLORMODE_16) {
        Bitmap_FillRect4bpp(&bmp, x, y, width, height, color);
    } else {
        Bitmap_FillRect8bpp(&bmp, x, y, width, height, color);
    }
}

#define CopyGlyph4bpp(glyphPixels, srcX, srcY, srcWidth, srcHeight, windowPixels, destX, destY, destWidth, table) \
    {                                                                                                             \
        int srcJ, destJ, srcI, destI, bits;                                                                       \
        uint8_t toOrr;                                                                                                 \
        uint8_t tableFlag;                                                                                             \
        uint8_t tableBit;                                                                                              \
        uint8_t *dest;                                                                                                 \
        const uint8_t *src;                                                                                            \
        uint32_t pixelData;                                                                                            \
                                                                                                                  \
        src = glyphPixels + (srcY / 8 * 64) + (srcX / 8 * 32);                                                    \
        if (srcY == 0) {                                                                                          \
            destI = destY + srcY;                                                                                 \
            tableBit = table & 0xFF;                                                                              \
        } else {                                                                                                  \
            destI = destY + srcY;                                                                                 \
            for (srcI = 0; srcI < 8; srcI++) {                                                                    \
                if (((table >> srcI) & 1) != 0) {                                                                 \
                    destI++;                                                                                      \
                }                                                                                                 \
            }                                                                                                     \
            tableBit = table >> 8;                                                                                \
        }                                                                                                         \
        for (srcI = 0; srcI < srcHeight; srcI++) {                                                                \
            pixelData = *(uint32_t *)src;                                                                              \
            tableFlag = (tableBit >> srcI) & 1;                                                                   \
            for (srcJ = 0, destJ = destX + srcX; srcJ < srcWidth; srcJ++, destJ++) {                              \
                dest = CalcPixelAddressFromBlit4bpp(windowPixels, destJ, destI, destWidth);                       \
                toOrr = (pixelData >> (srcJ * 4)) & 0xF;                                                          \
                if (toOrr != 0) {                                                                                 \
                    bits = (destJ & 1) * 4;                                                                       \
                    toOrr = (toOrr << bits) | (*dest & (0xF0 >> bits));                                           \
                    *dest = toOrr;                                                                                \
                    if (tableFlag) {                                                                              \
                        dest = CalcPixelAddressFromBlit4bpp(windowPixels, destJ, destI + 1, destWidth);           \
                        *dest = toOrr;                                                                            \
                    }                                                                                             \
                }                                                                                                 \
            }                                                                                                     \
            if (tableFlag) {                                                                                      \
                destI += 2;                                                                                       \
            } else {                                                                                              \
                destI += 1;                                                                                       \
            }                                                                                                     \
            src += 4;                                                                                             \
        }                                                                                                         \
    }

#define CopyGlyph8bpp(glyphPixels, srcX, srcY, srcWidth, srcHeight, windowPixels, destX, destY, destWidth, table) \
    {                                                                                                             \
        int srcJ, destJ, srcI, destI;                                                                             \
        uint8_t toOrr;                                                                                                 \
        uint8_t tableFlag;                                                                                             \
        uint8_t tableBit;                                                                                              \
        uint8_t *dest;                                                                                                 \
        const uint8_t *src;                                                                                            \
        uint8_t *pixelData;                                                                                            \
                                                                                                                  \
        src = glyphPixels + (srcY / 8 * 128) + (srcX / 8 * 64);                                                   \
        if (srcY == 0) {                                                                                          \
            destI = destY + srcY;                                                                                 \
            tableBit = table & 0xFF;                                                                              \
        } else {                                                                                                  \
            destI = destY + srcY;                                                                                 \
            for (srcI = 0; srcI < 8; srcI++) {                                                                    \
                if (((table >> srcI) & 1) != 0) {                                                                 \
                    destI++;                                                                                      \
                }                                                                                                 \
            }                                                                                                     \
            tableBit = table >> 8;                                                                                \
        }                                                                                                         \
        for (srcI = 0; srcI < srcHeight; srcI++) {                                                                \
            pixelData = (uint8_t *)src;                                                                                \
            tableFlag = (tableBit >> srcI) & 1;                                                                   \
            for (srcJ = 0, destJ = destX + srcX; srcJ < srcWidth; srcJ++, destJ++) {                              \
                dest = CalcPixelAddressFromBlit8bpp(windowPixels, destJ, destI, destWidth);                       \
                toOrr = pixelData[srcJ];                                                                          \
                if (toOrr != 0) {                                                                                 \
                    *dest = toOrr;                                                                                \
                    if (tableFlag) {                                                                              \
                        dest = CalcPixelAddressFromBlit8bpp(windowPixels, destJ, destI + 1, destWidth);           \
                        *dest = toOrr;                                                                            \
                    }                                                                                             \
                }                                                                                                 \
            }                                                                                                     \
            if (tableFlag) {                                                                                      \
                destI += 2;                                                                                       \
            } else {                                                                                              \
                destI += 1;                                                                                       \
            }                                                                                                     \
            src += 8;                                                                                             \
        }                                                                                                         \
    }

void Window_CopyGlyph(Window *window, const uint8_t *glyphPixels, uint16_t srcWidth, uint16_t srcHeight, uint16_t destX, uint16_t destY, uint16_t table) {
    uint8_t *windowPixels = window->pixels;
    uint16_t destWidth = window->width * 8, destHeight = window->height * 8;
    int srcRight, srcBottom;
    uint8_t glyphSizeParam;

    if (destWidth - destX < srcWidth) {
        srcRight = destWidth - destX;
    } else {
        srcRight = srcWidth;
    }
    if (destHeight - destY < srcHeight) {
        srcBottom = destHeight - destY;
    } else {
        srcBottom = srcHeight;
    }

    glyphSizeParam = 0;
    if (srcRight > 8) {
        glyphSizeParam |= 1;
    }
    if (srcBottom > 8) {
        glyphSizeParam |= 2;
    }

    if (window->colorMode == BG_COLOR_MODE_4BPP) {
        switch (glyphSizeParam) {
            case 0: // 1x1
                CopyGlyph4bpp(glyphPixels, 0, 0, srcRight, srcBottom, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                return;

            case 1: // 2x1
                CopyGlyph4bpp(glyphPixels, 0, 0, 8, srcBottom, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                CopyGlyph4bpp(glyphPixels, 8, 0, srcRight - 8, srcBottom, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                return;

            case 2: // 1x2
                CopyGlyph4bpp(glyphPixels, 0, 0, srcRight, 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                CopyGlyph4bpp(glyphPixels, 0, 8, srcRight, srcBottom - 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                return;

            case 3: // 2x2
                CopyGlyph4bpp(glyphPixels, 0, 0, 8, 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                CopyGlyph4bpp(glyphPixels, 8, 0, srcRight - 8, 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                CopyGlyph4bpp(glyphPixels, 0, 8, 8, srcBottom - 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                CopyGlyph4bpp(glyphPixels, 8, 8, srcRight - 8, srcBottom - 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                return;
        }
    } else {
        uint8_t *convertedSrc = Convert4bppTo8bpp(glyphPixels, srcWidth * 4 * srcHeight * 8, window->palette);
        switch (glyphSizeParam) {
            case 0: // 1x1
                CopyGlyph8bpp(convertedSrc, 0, 0, srcRight, srcBottom, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                break;

            case 1: // 2x1
                CopyGlyph8bpp(convertedSrc, 0, 0, 8, srcBottom, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                CopyGlyph8bpp(convertedSrc, 8, 0, srcRight - 8, srcBottom, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                break;

            case 2: // 1x2
                CopyGlyph8bpp(convertedSrc, 0, 0, srcRight, 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                CopyGlyph8bpp(convertedSrc, 0, 8, srcRight, srcBottom - 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                break;

            case 3: // 2x2
                CopyGlyph8bpp(convertedSrc, 0, 0, 8, 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                CopyGlyph8bpp(convertedSrc, 8, 0, srcRight - 8, 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                CopyGlyph8bpp(convertedSrc, 0, 8, 8, srcBottom - 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                CopyGlyph8bpp(convertedSrc, 8, 8, srcRight - 8, srcBottom - 8, windowPixels, destX, destY, ConvertPixelsToTiles(destWidth), table);
                break;
        }
        Heap_Free(convertedSrc);
    }
}
