#include "bg_window.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "gx_layers.h"
#include "heap.h"
#include "math_util.h"
#include "nitro/gx/gx_bgcnt.h"
#include "nitro/gx/gx_load.h"
#include "nitro/mi/memory.h"
#include "nitro/mi/uncompress.h"

static u8 ConvertToGxBgScreenSize(u8 bgScreenSize, u8 bgType);

static void GetBgScreenTileDimensions(u8 bgScreenSize, u8 *outXTiles, u8 *outYTiles);

static void UpdateBgOffsetWithVal(Background *bg, enum BgOffsetUpdateOp op, int val);

static void ResetBgAffineTransforms(BgConfig *bgConfig, u8 bgLayer);

static void CopyOrDecompressData(const void *src, void *dest, u32 size);

static void LoadBgVRAMScr(u8 bgLayer, void *src, u32 offset, u32 size);

static void LoadBgVRAMChar(u8 bgLayer, void *src, u32 offset, u32 size);

static u16 CalcTilemapIndexFromCoords(u8 x, u8 y, u8 bgScreenSize);

static void CopyToBgTilemapRectText(Background *bg, u8 destX, u8 destY, u8 destWidth, u8 destHeight, u16 *src, u8 srcX, u8 srcY, u8 srcWidth, u8 srcHeight,
                                    u8 mode);

static void CopyToBgTilemapRectAffine(Background *bg, u8 destX, u8 destY, u8 destWidth, u8 destHeight, u8 *src, u8 srcX, u8 srcY, u8 srcWidth, u8 srcHeight,
                                      u8 mode);

static void FillBgTilemapRectText(Background *bg, u16 fillVal, u8 x, u8 y, u8 width, u8 height, u8 palette);

static void FillBgTilemapRectAffine(Background *bg, u8 fillVal, u8 x, u8 y, u8 width, u8 height);

static void Copy4bppTo8bpp(const u8 *src, u32 size, u8 *dest, u8 palette);

static void *Convert4bppTo8bpp(const u8 *src, u32 size, u8 palette, u32 heapID);

static void CopyWindowToVramText(Window *window);

static void CopyWindowToVramAffine(Window *window);

static void PutWindowToTilemapText(Window *window);

static void PutWindowToTilemapAffine(Window *window);

BgConfig *BgConfig_New(enum HeapID heapID) {
    BgConfig *bgConfig = Heap_Alloc(heapID, sizeof(BgConfig));

    memset(bgConfig, 0, sizeof(BgConfig));

    bgConfig->heapID = heapID;
    bgConfig->scrollScheduled = 0;
    bgConfig->bufferTransferScheduled = 0;

    return bgConfig;
}

enum HeapID BgConfig_GetHeapID(BgConfig *bgConfig) {
    return bgConfig->heapID;
}


void Bg_InitFromTemplate(BgConfig *bgConfig, u8 bgLayer, const BgTemplate *bgTemplate, u8 bgType) {
    u8 screenSize = ConvertToGxBgScreenSize(bgTemplate->screenSize, bgType);

    switch (bgLayer) {
        case BG_LAYER_MAIN_0:
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, TRUE);
            G2_SetBG0Control(screenSize, bgTemplate->colorMode, bgTemplate->screenBase, bgTemplate->charBase, bgTemplate->bgExtPltt);
            G2_SetBG0Priority(bgTemplate->priority);
            G2_BG0Mosaic(bgTemplate->mosaic);
            break;

        case BG_LAYER_MAIN_1:
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, TRUE);
            G2_SetBG1Control(screenSize, bgTemplate->colorMode, bgTemplate->screenBase, bgTemplate->charBase, bgTemplate->bgExtPltt);
            G2_SetBG1Priority(bgTemplate->priority);
            G2_BG1Mosaic(bgTemplate->mosaic);
            break;

        case BG_LAYER_MAIN_2:
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, TRUE);

            switch (bgType) {
                default: case BG_TYPE_STATIC:
                    G2_SetBG2ControlText(screenSize, bgTemplate->colorMode, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
                case BG_TYPE_AFFINE:
                    G2_SetBG2ControlAffine(screenSize, bgTemplate->areaOver, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
                case BG_TYPE_STATIC_WITH_AFFINE: G2_SetBG2Control256x16Affine(screenSize, bgTemplate->areaOver, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
            }

            G2_SetBG2Priority(bgTemplate->priority);
            G2_BG2Mosaic(bgTemplate->mosaic);
            break;

        case BG_LAYER_MAIN_3:
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, TRUE);

            switch (bgType) {
                default: case BG_TYPE_STATIC:
                    G2_SetBG3ControlText(screenSize, bgTemplate->colorMode, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
                case BG_TYPE_AFFINE:
                    G2_SetBG3ControlAffine(screenSize, bgTemplate->areaOver, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
                case BG_TYPE_STATIC_WITH_AFFINE: G2_SetBG3Control256x16Affine(screenSize, bgTemplate->areaOver, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
            }

            G2_SetBG3Priority(bgTemplate->priority);
            G2_BG3Mosaic(bgTemplate->mosaic);
            break;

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

            switch (bgType) {
                default: case BG_TYPE_STATIC:
                    G2S_SetBG2ControlText(screenSize, bgTemplate->colorMode, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
                case BG_TYPE_AFFINE:
                    G2S_SetBG2ControlAffine(screenSize, bgTemplate->areaOver, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
                case BG_TYPE_STATIC_WITH_AFFINE: G2S_SetBG2Control256x16Affine(screenSize, bgTemplate->areaOver, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
            }

            G2S_SetBG2Priority(bgTemplate->priority);
            G2S_BG2Mosaic(bgTemplate->mosaic);
            break;

        case BG_LAYER_SUB_3:
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, 1);

            switch (bgType) {
                default: case BG_TYPE_STATIC:
                    G2S_SetBG3ControlText(screenSize, bgTemplate->colorMode, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
                case BG_TYPE_AFFINE:
                    G2S_SetBG3ControlAffine(screenSize, bgTemplate->areaOver, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
                case BG_TYPE_STATIC_WITH_AFFINE: G2S_SetBG3Control256x16Affine(screenSize, bgTemplate->areaOver, bgTemplate->screenBase, bgTemplate->charBase);
                    break;
            }

            G2S_SetBG3Priority(bgTemplate->priority);
            G2S_BG3Mosaic(bgTemplate->mosaic);
            break;
    }

    bgConfig->bgs[bgLayer].rotation = 0;
    bgConfig->bgs[bgLayer].xScale = FX32_ONE;
    bgConfig->bgs[bgLayer].yScale = FX32_ONE;
    bgConfig->bgs[bgLayer].xCenter = 0;
    bgConfig->bgs[bgLayer].yCenter = 0;

    if (bgTemplate->bufferSize) {
        bgConfig->bgs[bgLayer].tilemapBuffer = Heap_Alloc(bgConfig->heapID, bgTemplate->bufferSize);

        MI_CpuClear16(bgConfig->bgs[bgLayer].tilemapBuffer, bgTemplate->bufferSize);

        bgConfig->bgs[bgLayer].bufferSize = bgTemplate->bufferSize;
        bgConfig->bgs[bgLayer].baseTile = bgTemplate->baseTile;
    } else {
        bgConfig->bgs[bgLayer].tilemapBuffer = NULL;
        bgConfig->bgs[bgLayer].bufferSize = 0;
        bgConfig->bgs[bgLayer].baseTile = 0;
    }

    bgConfig->bgs[bgLayer].screenSize = bgTemplate->screenSize;
    bgConfig->bgs[bgLayer].type = bgType;
    bgConfig->bgs[bgLayer].colorMode = bgTemplate->colorMode;

    if (bgType == BG_TYPE_STATIC && bgTemplate->colorMode == GX_BG_COLORMODE_16) {
        bgConfig->bgs[bgLayer].tileSize = TILE_SIZE_4BPP;
    } else {
        bgConfig->bgs[bgLayer].tileSize = TILE_SIZE_8BPP;
    }

    Bg_SetOffset(bgConfig, bgLayer, 0, bgTemplate->x);
    Bg_SetOffset(bgConfig, bgLayer, 3, bgTemplate->y);
}

static u8 ConvertToGxBgScreenSize(u8 bgScreenSize, u8 bgType) {
    switch (bgType) {
        case BG_TYPE_STATIC:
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
            break;

        case BG_TYPE_AFFINE:
            if (bgScreenSize == BG_SCREEN_SIZE_128x128) {
                return GX_BG_SCRSIZE_AFFINE_128x128;
            }

            if (bgScreenSize == BG_SCREEN_SIZE_256x256) {
                return GX_BG_SCRSIZE_AFFINE_256x256;
            }

            if (bgScreenSize == BG_SCREEN_SIZE_512x512) {
                return GX_BG_SCRSIZE_AFFINE_512x512;
            }

            if (bgScreenSize == BG_SCREEN_SIZE_1024x1024) {
                return GX_BG_SCRSIZE_AFFINE_1024x1024;
            }
            break;

        case BG_TYPE_STATIC_WITH_AFFINE:
            if (bgScreenSize == BG_SCREEN_SIZE_128x128) {
                return GX_BG_SCRSIZE_256x16PLTT_128x128;
            }

            if (bgScreenSize == BG_SCREEN_SIZE_256x256) {
                return GX_BG_SCRSIZE_256x16PLTT_256x256;
            }

            if (bgScreenSize == BG_SCREEN_SIZE_512x512) {
                return GX_BG_SCRSIZE_256x16PLTT_512x512;
            }

            if (bgScreenSize == BG_SCREEN_SIZE_1024x1024) {
                return GX_BG_SCRSIZE_256x16PLTT_1024x1024;
            }
            break;
    }

    return BG_SCREEN_SIZE_128x128;
}

static void GetBgScreenTileDimensions(u8 bgScreenSize, u8 *outXTiles, u8 *outYTiles) {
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

void Bg_FreeTilemapBuffer(BgConfig *bgConfig, u8 bgLayer) {
    if (bgConfig->bgs[bgLayer].tilemapBuffer == NULL) {
        return;
    }

    Heap_Free(bgConfig->bgs[bgLayer].tilemapBuffer);
    bgConfig->bgs[bgLayer].tilemapBuffer = NULL;
}

void Bg_SetOffset(BgConfig *bgConfig, u8 bgLayer, u8 bgUpdateOffsetOp, int val) {
    UpdateBgOffsetWithVal(&bgConfig->bgs[bgLayer], bgUpdateOffsetOp, val);

    int hOffset = bgConfig->bgs[bgLayer].xOffset;
    int vOffset = bgConfig->bgs[bgLayer].yOffset;

    switch (bgLayer) {
        case BG_LAYER_MAIN_0:
            G2_SetBG0Offset(hOffset, vOffset);
            return;

        case BG_LAYER_MAIN_1:
            G2_SetBG1Offset(hOffset, vOffset);
            return;

        case BG_LAYER_MAIN_2:
            if (bgConfig->bgs[BG_LAYER_MAIN_2].type == BG_TYPE_STATIC) {
                G2_SetBG2Offset(hOffset, vOffset);
            } else {
                ResetBgAffineTransforms(bgConfig, BG_LAYER_MAIN_2);
            }
            return;

        case BG_LAYER_MAIN_3:
            if (bgConfig->bgs[BG_LAYER_MAIN_3].type == BG_TYPE_STATIC) {
                G2_SetBG3Offset(hOffset, vOffset);
            } else {
                ResetBgAffineTransforms(bgConfig, BG_LAYER_MAIN_3);
            }
            return;

        case BG_LAYER_SUB_0:
            G2S_SetBG0Offset(hOffset, vOffset);
            return;

        case BG_LAYER_SUB_1:
            G2S_SetBG1Offset(hOffset, vOffset);
            return;

        case BG_LAYER_SUB_2:
            if (bgConfig->bgs[BG_LAYER_SUB_2].type == BG_TYPE_STATIC) {
                G2S_SetBG2Offset(hOffset, vOffset);
            } else {
                ResetBgAffineTransforms(bgConfig, BG_LAYER_SUB_2);
            }
            return;

        case BG_LAYER_SUB_3:
            if (bgConfig->bgs[BG_LAYER_SUB_3].type == BG_TYPE_STATIC) {
                G2S_SetBG3Offset(hOffset, vOffset);
            } else {
                ResetBgAffineTransforms(bgConfig, BG_LAYER_SUB_3);
            }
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

void Bg_SetAffineParams(BgConfig *bgConfig, u8 bgLayer, const MtxFx22 *mtx, int centerX, int centerY) {
    switch (bgLayer) {
        case BG_LAYER_MAIN_2:
            G2_SetBG2Affine(mtx, centerX, centerY, bgConfig->bgs[bgLayer].xOffset, bgConfig->bgs[bgLayer].yOffset);
            return;

        case BG_LAYER_MAIN_3:
            G2_SetBG3Affine(mtx, centerX, centerY, bgConfig->bgs[bgLayer].xOffset, bgConfig->bgs[bgLayer].yOffset);
            return;

        case BG_LAYER_SUB_2:
            G2S_SetBG2Affine(mtx, centerX, centerY, bgConfig->bgs[bgLayer].xOffset, bgConfig->bgs[bgLayer].yOffset);
            return;

        case BG_LAYER_SUB_3:
            G2S_SetBG3Affine(mtx, centerX, centerY, bgConfig->bgs[bgLayer].xOffset, bgConfig->bgs[bgLayer].yOffset);
            return;
    }
}

static void ResetBgAffineTransforms(BgConfig *bgConfig, u8 bgLayer) {
    MtxFx22 mtx;
    CreateAffineTransformationMatrix(&mtx, 0, FX32_ONE, FX32_ONE, AFFINE_MODE_NORMAL);
    Bg_SetAffineParams(bgConfig, bgLayer, &mtx, 0, 0);
}

static void CopyOrDecompressData(const void *src, void *dest, u32 size) {
    if (size == 0) {
        MI_UncompressLZ8(src, dest);
        return;
    }

    MI_CpuCopy16(src, dest, size);
}

void Bg_CopyTilemapBufferToVRAM(BgConfig *bgConfig, u8 bgLayer) {
    Bg_CopyTilemapBufferRangeToVRAM(bgConfig, bgLayer, bgConfig->bgs[bgLayer].tilemapBuffer, bgConfig->bgs[bgLayer].bufferSize,
                                    bgConfig->bgs[bgLayer].baseTile);
}

void Bg_CopyTilemapBufferRangeToVRAM(BgConfig *bgConfig, u8 bgLayer, void *src, u32 size, u32 offset) {
    if (size == 0) {
        void *buf = bgConfig->bgs[bgLayer].tilemapBuffer;
        if (buf != NULL) {
            CopyOrDecompressData(src, buf, size);
            LoadBgVRAMScr(bgLayer, buf, bgConfig->bgs[bgLayer].baseTile * 2, bgConfig->bgs[bgLayer].bufferSize);

            return;
        }

        u32 decompressedSize = MI_GetUncompressedSize(src);
        void *tmp = Heap_AllocAtEnd(bgConfig->heapID, decompressedSize);

        CopyOrDecompressData(src, tmp, size);
        LoadBgVRAMScr(bgLayer, tmp, offset * 2, decompressedSize);
        Heap_Free(tmp);

        return;
    }

    LoadBgVRAMScr(bgLayer, src, offset * 2, size);
}

static void LoadBgVRAMScr(u8 bgLayer, void *src, u32 offset, u32 size) {
    DC_FlushRange(src, size);

    switch (bgLayer) {
        case BG_LAYER_MAIN_0:
            GX_LoadBG0Scr(src, offset, size);
            return;

        case BG_LAYER_MAIN_1:
            GX_LoadBG1Scr(src, offset, size);
            return;

        case BG_LAYER_MAIN_2:
            GX_LoadBG2Scr(src, offset, size);
            return;

        case BG_LAYER_MAIN_3:
            GX_LoadBG3Scr(src, offset, size);
            return;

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

void Bg_LoadTilemapBuffer(BgConfig *bgConfig, u8 bgLayer, void *src, u32 size) {
    CopyOrDecompressData(src, bgConfig->bgs[bgLayer].tilemapBuffer, size);
}

void Bg_LoadTiles(BgConfig *bgConfig, u8 bgLayer, void *src, u32 size, u32 tileStart) {
    if (bgConfig->bgs[bgLayer].colorMode == GX_BG_COLORMODE_16) {
        Bg_LoadTilesToVRAM(bgConfig, bgLayer, src, size, tileStart * TILE_SIZE_4BPP);
    } else {
        Bg_LoadTilesToVRAM(bgConfig, bgLayer, src, size, tileStart * TILE_SIZE_8BPP);
    }
}

void Bg_LoadTilesToVRAM(BgConfig *bgConfig, u8 bgLayer, void *src, u32 size, u32 offset) {
    if (size == 0) {
        u32 decompressedSize = MI_GetUncompressedSize(src);
        void *tmp = Heap_AllocAtEnd(bgConfig->heapID, decompressedSize);

        CopyOrDecompressData(src, tmp, size);
        LoadBgVRAMChar(bgLayer, tmp, offset, decompressedSize);
        Heap_Free(tmp);

        return;
    }

    LoadBgVRAMChar(bgLayer, (void *) src, offset, size);
}

static void LoadBgVRAMChar(u8 bgLayer, void *src, u32 offset, u32 size) {
    DC_FlushRange(src, size);

    switch (bgLayer) {
        case BG_LAYER_MAIN_0:
            GX_LoadBG0Char(src, offset, size);
            return;

        case BG_LAYER_MAIN_1:
            GX_LoadBG1Char(src, offset, size);
            return;

        case BG_LAYER_MAIN_2:
            GX_LoadBG2Char(src, offset, size);
            return;

        case BG_LAYER_MAIN_3:
            GX_LoadBG3Char(src, offset, size);
            return;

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

void Bg_FillTilesRange(BgConfig *bgConfig, u32 bgLayer, u32 fillVal, u32 numTiles, u32 offset) {
    u32 *buf;
    u32 size = numTiles * bgConfig->bgs[bgLayer].tileSize;
    buf = Heap_AllocAtEnd(bgConfig->heapID, size);

    if (bgConfig->bgs[bgLayer].tileSize == TILE_SIZE_4BPP) {
        fillVal = (fillVal << 12) | (fillVal << 8) | (fillVal << 4) | fillVal;
        fillVal |= (fillVal << 16);
    } else {
        fillVal = (fillVal << 24) | (fillVal << 16) | (fillVal << 8) | fillVal;
    }

    MI_CpuFillFast(buf, fillVal, size);
    LoadBgVRAMChar(bgLayer, buf, offset * bgConfig->bgs[bgLayer].tileSize, size);
    Heap_Free(buf);
}

static u16 CalcTilemapIndexFromCoords(u8 x, u8 y, u8 bgScreenSize) {
    u16 ret;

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

static u16 CalcTilemapIndexFromCoordsWidthHeight(u8 x, u8 y, u8 width, u8 height) {
    u8 coordType = 0;
    u16 tilemapIndex = 0;
    s16 adjustedWidth = width - 32;
    s16 adjustedHeight = height - 32;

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

void Bg_LoadToTilemapRect(BgConfig *bgConfig, u8 bgLayer, const void *src, u8 destX, u8 destY, u8 destWidth, u8 destHeight) {
    Bg_CopyToTilemapRect(bgConfig, bgLayer, destX, destY, destWidth, destHeight, src, 0, 0, destWidth, destHeight);
}

void Bg_CopyToTilemapRect(BgConfig *bgConfig, u8 bgLayer, u8 destX, u8 destY, u8 destWidth, u8 destHeight, const void *src, u8 srcX, u8 srcY, u8 srcWidth,
                          u8 srcHeight) {
    if (bgConfig->bgs[bgLayer].type != BG_TYPE_AFFINE) {
        CopyToBgTilemapRectText(&bgConfig->bgs[bgLayer], destX, destY, destWidth, destHeight, (u16 *) src, srcX, srcY, srcWidth, srcHeight,
                                TILEMAP_COPY_SRC_FLAT);
    } else {
        CopyToBgTilemapRectAffine(&bgConfig->bgs[bgLayer], destX, destY, destWidth, destHeight, (u8 *) src, srcX, srcY, srcWidth, srcHeight,
                                  TILEMAP_COPY_SRC_FLAT);
    }
}

static void CopyToBgTilemapRectText(Background *bg, u8 destX, u8 destY, u8 destWidth, u8 destHeight, u16 *src, u8 srcX, u8 srcY, u8 srcWidth, u8 srcHeight,
                                    u8 mode) {
    u16 *dest = bg->tilemapBuffer;
    if (dest == NULL) {
        return;
    }

    u8 widthTiles, heightTiles;
    GetBgScreenTileDimensions(bg->screenSize, &widthTiles, &heightTiles);

    u8 i, j;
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

static void CopyToBgTilemapRectAffine(Background *bg, u8 destX, u8 destY, u8 destWidth, u8 destHeight, u8 *src, u8 srcX, u8 srcY, u8 srcWidth, u8 srcHeight,
                                      u8 mode) {
    u8 *dest = bg->tilemapBuffer;
    if (dest == NULL) {
        return;
    }

    u8 widthTiles, heightTiles;
    GetBgScreenTileDimensions(bg->screenSize, &widthTiles, &heightTiles);

    u8 i, j;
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

void Bg_FillTilemapRect(BgConfig *bgConfig, u8 bgLayer, u16 fillVal, u8 x, u8 y, u8 width, u8 height, u8 palette) {
    if (bgConfig->bgs[bgLayer].type != BG_TYPE_AFFINE) {
        FillBgTilemapRectText(&bgConfig->bgs[bgLayer], fillVal, x, y, width, height, palette);
    } else {
        FillBgTilemapRectAffine(&bgConfig->bgs[bgLayer], fillVal, x, y, width, height);
    }
}

static void FillBgTilemapRectText(Background *bg, u16 fillVal, u8 x, u8 y, u8 width, u8 height, u8 palette) {
    u16 *dest = bg->tilemapBuffer;
    if (dest == NULL) {
        return;
    }

    u8 widthTiles, heightTiles;
    GetBgScreenTileDimensions(bg->screenSize, &widthTiles, &heightTiles);

    u8 i, j;
    for (i = y; i < y + height; i++) {
        if (i >= heightTiles) {
            break;
        }

        for (j = x; j < x + width; j++) {
            if (j >= widthTiles) {
                break;
            }

            u16 idx = CalcTilemapIndexFromCoords(j, i, bg->screenSize);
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

static void FillBgTilemapRectAffine(Background *bg, u8 fillVal, u8 x, u8 y, u8 width, u8 height) {
    u8 *dest = bg->tilemapBuffer;
    if (dest == NULL) {
        return;
    }

    u8 widthTiles, heightTiles;
    GetBgScreenTileDimensions(bg->screenSize, &widthTiles, &heightTiles);

    u8 i, j;
    for (i = y; i < y + height; i++) {
        if (i >= heightTiles) {
            break;
        }

        for (j = x; j < x + width; j++) {
            if (j >= widthTiles) {
                break;
            }

            dest[CalcTilemapIndexFromCoords(j, i, bg->screenSize)] = fillVal;
        }
    }
}

void Bg_FillTilemap(BgConfig *bgConfig, u8 bgLayer, u16 fillVal) {
    if (bgConfig->bgs[bgLayer].tilemapBuffer == NULL) {
        return;
    }

    MI_CpuFill16(bgConfig->bgs[bgLayer].tilemapBuffer, fillVal, bgConfig->bgs[bgLayer].bufferSize);
    Bg_CopyTilemapBufferToVRAM(bgConfig, bgLayer);
}

static void Copy4bppTo8bpp(const u8 *src, u32 size, u8 *dest, u8 palette) {
    palette <<= 4;

    for (u32 i = 0; i < size; i++) {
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

static void *Convert4bppTo8bpp(const u8 *src, u32 size, u8 palette, u32 heapID) {
    void *dest = Heap_Alloc(heapID, size * 2);
    Copy4bppTo8bpp(src, size, dest, palette);

    return dest;
}

void *Bg_GetTilemapBuffer(BgConfig *bgConfig, u8 bgLayer) {
    return bgConfig->bgs[bgLayer].tilemapBuffer;
}

#define CalcPixelAddressFromBlit4bpp(ptr, x, y, width) ((u8 *)((ptr) + (((x) >> 1) & 3) + (((x) << 2) & 0x3FE0) + ((((y) << 2) & 0x3FE0) * (width)) + (((u32)(((y) << 2) & 0x1C)))))
#define CalcPixelAddressFromBlit8bpp(ptr, x, y, width) ((u8 *)((ptr) + ((x) & 7) + (((x) << 3) & 0x7FC0) + ((((y) << 3) & 0x7FC0) * (width)) + (((u32)(((y) << 3) & 0x38)))))
#define ConvertPixelsToTiles(x)                        (((x) + ((x) & 7)) >> 3)

void Bitmap_FillRect4bpp(const Bitmap *bitmap, u16 x, u16 y, u16 width, u16 height, u8 fillVal) {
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
            u8 *pixels = CalcPixelAddressFromBlit4bpp(bitmap->pixels, j, i, blitWidth);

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

void Bitmap_FillRect8bpp(const Bitmap *bitmap, u16 x, u16 y, u16 width, u16 height, u8 fillVal) {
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
            u8 *pixels = CalcPixelAddressFromBlit8bpp(bitmap->pixels, j, i, blitWidth);
            *pixels = fillVal;
        }
    }
}

Window *Window_New(enum HeapID heapID, u8 winCount) {
    Window *windows = (Window *) Heap_Alloc(heapID, sizeof(Window) * winCount);

    for (u16 i = 0; i < winCount; i++) {
        Window_Init(&windows[i]);
    }

    return windows;
}

void Window_Init(Window *window) {
    window->bgConfig = NULL;
    window->bgLayer = 0xFF;
    window->tilemapLeft = 0;
    window->tilemapTop = 0;
    window->width = 0;
    window->height = 0;
    window->palette = 0;
    window->baseTile = 0;
    window->pixels = NULL;
    window->colorMode = BG_COLOR_MODE_4BPP;
}

void Window_Add(BgConfig *bgConfig, Window *window, u8 bgLayer, u8 tilemapLeft, u8 tilemapTop, u8 width, u8 height, u8 palette, u16 baseTile) {
    if (bgConfig->bgs[bgLayer].tilemapBuffer == NULL) {
        return;
    }

    u32 size = width * height * bgConfig->bgs[bgLayer].tileSize;
    void *pixels = Heap_Alloc(bgConfig->heapID, size);

    if (pixels == NULL) {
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

    window->bgConfig = NULL;
    window->bgLayer = 0xFF;
    window->tilemapLeft = 0;
    window->tilemapTop = 0;
    window->width = 0;
    window->height = 0;
    window->palette = 0;
    window->baseTile = 0;
    window->pixels = NULL;
}

typedef void (*WindowFunc)(Window *);

static const WindowFunc sCopyWindowToVramFuncs[] = {
    [BG_TYPE_STATIC] = CopyWindowToVramText, [BG_TYPE_AFFINE] = CopyWindowToVramAffine, [BG_TYPE_STATIC_WITH_AFFINE] = CopyWindowToVramText,
};

static const WindowFunc sPutWindowToTilemapFuncs[] = {
    [BG_TYPE_STATIC] = PutWindowToTilemapText, [BG_TYPE_AFFINE] = PutWindowToTilemapAffine, [BG_TYPE_STATIC_WITH_AFFINE] = PutWindowToTilemapText,
};


static const u8 sScreenSizeToTilemapWidth[] = {
    [BG_SCREEN_SIZE_128x128] = 0x10, [BG_SCREEN_SIZE_256x256] = 0x20, [BG_SCREEN_SIZE_256x512] = 0x20, [BG_SCREEN_SIZE_512x256] = 0x20,
    [BG_SCREEN_SIZE_512x512] = 0x20, [BG_SCREEN_SIZE_1024x1024] = 0x20,
};

void Window_CopyToVRAM(Window *window) {
    GF_ASSERT(window != NULL);
    GF_ASSERT(window->bgConfig != NULL);
    GF_ASSERT(window->bgLayer < BG_LAYER_MAX);
    GF_ASSERT(window->bgConfig->bgs[window->bgLayer].type < NELEMS(sCopyWindowToVramFuncs));

    sCopyWindowToVramFuncs[window->bgConfig->bgs[window->bgLayer].type](window);
}

void Window_PutToTilemap(Window *window) {
    sPutWindowToTilemapFuncs[window->bgConfig->bgs[window->bgLayer].type](window);
}

static void PutWindowToTilemapText(Window *window) {
    u32 x, y, tilemapRight, tilemapBottom, tile, idx, tilemapWidth;
    u16 *tilemap = window->bgConfig->bgs[window->bgLayer].tilemapBuffer;

    if (tilemap == NULL) {
        return;
    }

    tilemapWidth = 32; // required to match
    tile = window->baseTile;
    tilemapRight = window->tilemapLeft + window->width;
    tilemapBottom = window->tilemapTop + window->height;

    for (y = window->tilemapTop; y < tilemapBottom; y++) {
        for (x = window->tilemapLeft; x < tilemapRight; x++) {
            idx = ((y & 0x20) * 32) + ((x & 0x20) * 32) + ((y & 0x1F) * tilemapWidth) + (x & 0x1F);
            tilemap[idx] = tile | (window->palette << 12);
            tile++;
        }
    }
}

static void PutWindowToTilemapAffine(Window *window) {
    if (window->bgConfig->bgs[window->bgLayer].tilemapBuffer == NULL) {
        return;
    }

    int x, y, tile, tilemapWidth;
    u8 *tilemap;

    tilemapWidth = sScreenSizeToTilemapWidth[window->bgConfig->bgs[window->bgLayer].screenSize];
    tilemap = (u8 *) (window->bgConfig->bgs[window->bgLayer].tilemapBuffer) + window->tilemapTop * tilemapWidth + window->tilemapLeft;
    tile = window->baseTile;

    for (y = 0; y < window->height; y++) {
        for (x = 0; x < window->width; x++) {
            tilemap[x] = tile++;
        }

        tilemap += tilemapWidth;
    }
}

static void CopyWindowToVramText(Window *window) {
    PutWindowToTilemapText(window);
    Window_LoadTiles(window);
    Bg_CopyTilemapBufferRangeToVRAM(window->bgConfig, window->bgLayer, window->bgConfig->bgs[window->bgLayer].tilemapBuffer,
                                    window->bgConfig->bgs[window->bgLayer].bufferSize, window->bgConfig->bgs[window->bgLayer].baseTile);
}

static void CopyWindowToVramAffine(Window *window) {
    PutWindowToTilemapAffine(window);

    Bg_CopyTilemapBufferRangeToVRAM(window->bgConfig, window->bgLayer, window->bgConfig->bgs[window->bgLayer].tilemapBuffer,
                                    window->bgConfig->bgs[window->bgLayer].bufferSize, window->bgConfig->bgs[window->bgLayer].baseTile);
    Bg_LoadTiles(window->bgConfig, window->bgLayer, window->pixels, window->width * window->height * 0x40, window->baseTile);
}

void Window_LoadTiles(Window *window) {
    u32 size = window->width * window->height * window->bgConfig->bgs[window->bgLayer].tileSize;
    Bg_LoadTiles(window->bgConfig, window->bgLayer, window->pixels, size, window->baseTile);
}

void Window_FillTilemap(Window *window, u8 val) {
    if (window->bgConfig->bgs[window->bgLayer].tileSize == TILE_SIZE_4BPP) {
        val = (val << 4) | val;
    }

    u32 fill = (val << 24) | (val << 16) | (val << 8) | val;
    u32 size = window->bgConfig->bgs[window->bgLayer].tileSize * window->width * window->height;

    MI_CpuFillFast(window->pixels, fill, size);
}

void Window_FillRectWithColor(Window *window, u8 color, u16 x, u16 y, u16 width, u16 height) {
    Bitmap bmp;

    bmp.pixels = window->pixels;
    bmp.width = window->width * 8;
    bmp.height = window->height * 8;

    if (window->bgConfig->bgs[window->bgLayer].colorMode == GX_BG_COLORMODE_16) {
        Bitmap_FillRect4bpp((const Bitmap *) &bmp, x, y, width, height, color);
    } else {
        Bitmap_FillRect8bpp((const Bitmap *) &bmp, x, y, width, height, color);
    }
}

#define CopyGlyph4bpp(glyphPixels, srcX, srcY, srcWidth, srcHeight, windowPixels, destX, destY, destWidth, table) \
    {                                                                                                             \
        int srcJ, destJ, srcI, destI, bits;                                                                       \
        u8 toOrr;                                                                                                 \
        u8 tableFlag;                                                                                             \
        u8 tableBit;                                                                                              \
        u8 *dest;                                                                                                 \
        const u8 *src;                                                                                            \
        u32 pixelData;                                                                                            \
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
            pixelData = *(u32 *)src;                                                                              \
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
        u8 toOrr;                                                                                                 \
        u8 tableFlag;                                                                                             \
        u8 tableBit;                                                                                              \
        u8 *dest;                                                                                                 \
        const u8 *src;                                                                                            \
        u8 *pixelData;                                                                                            \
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
            pixelData = (u8 *)src;                                                                                \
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

void Window_CopyGlyph(Window *window, const u8 *glyphPixels, u16 srcWidth, u16 srcHeight, u16 destX, u16 destY, u16 table) {
    u8 *windowPixels = window->pixels;
    u16 destWidth = window->width * 8, destHeight = window->height * 8;
    int srcRight, srcBottom;
    u8 glyphSizeParam;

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
        u8 *convertedSrc = Convert4bppTo8bpp(glyphPixels, srcWidth * 4 * srcHeight * 8, window->palette, window->bgConfig->heapID);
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
