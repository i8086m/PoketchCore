#include <stdio.h>
#include <string.h>

#include "rocket/rocket.h"
#include "rocket/rocket_state.h"
#include "nitro/gx/g2_oam.h"
#include "nitro/gx/gx.h"


uint32_t rocketFramebuffer[ROCKET_DISPLAY_WIDTH * ROCKET_DISPLAY_HEIGHT];

void rocketInit() {
    memset(&rocketGraphicsState, 0, sizeof(rocketGraphicsState));
    rocketGraphicsState.bgMosaicH = 1;
    rocketGraphicsState.bgMosaicV = 1;
    rocketGraphicsState.objMosaicH = 1;
    rocketGraphicsState.objMosaicV = 1;
}

// Lookup table for OAM dimensions
// [shape][size] to {width, height}
static const uint8_t sObjDimensions[3][4][2] = {
    {{8, 8}, {16, 16}, {32, 32}, {64, 64}}, // Square
    {{16, 8}, {32, 8}, {32, 16}, {64, 32}}, // Horizontal
    {{8, 16}, {8, 32}, {16, 32}, {32, 64}}, // Vertical
};


static uint32_t rgbToPixel(uint8_t r, uint8_t g, uint8_t b) {
    return (r << 16) | (g << 8) | b;
}

static uint32_t paletteIndexToPixel(const uint8_t *palette, uint8_t index, uint8_t paletteBank, bool iint8_tbpp) {
    if (index == 0) return 0x00000000;
    const uint16_t *pal16 = (const uint16_t *) palette;
    uint16_t color = iint8_tbpp ? pal16[index] : pal16[paletteBank * 16 + index];

    uint8_t r = ((color >> 0) & 0x1F) * 255 / 31;
    uint8_t g = ((color >> 5) & 0x1F) * 255 / 31;
    uint8_t b = ((color >> 10) & 0x1F) * 255 / 31;
    return rgbToPixel(r, g, b);
}

static void setPixel(uint32_t x, uint32_t y, uint32_t pixel) {
    if (x < ROCKET_DISPLAY_WIDTH && y < ROCKET_DISPLAY_HEIGHT) {
        rocketFramebuffer[y * ROCKET_DISPLAY_WIDTH + x] = pixel;
    }
}

void rocketRenderBg(uint32_t bgIndex) {
    if (rocketGraphicsState.bg[bgIndex].screenSize != GX_BG_SCRSIZE_TEXT_256x256) {
        printf("Yana kanji!!!!!!!!!!!!\n");
    }

    bool iint8_tbpp = (rocketGraphicsState.bg[bgIndex].colorMode != 0);

    const uint16_t *screenMap = (const uint16_t *) (rocketGraphicsState.bgVram + (rocketGraphicsState.bg[bgIndex].screenBase * 2048));

    // Assuming GX_BG_SCRSIZE_TEXT_256x256
    for (int tileY = 0; tileY < 32; tileY++) {
        for (int tileX = 0; tileX < 32; tileX++) {
            uint16_t entry = screenMap[tileY * 32 + tileX];

            uint16_t tileIndex = entry & 0x03FF;
            bool hFlip = (entry >> 10) & 0x1;
            bool vFlip = (entry >> 11) & 0x1;
            uint8_t paletteBank = (entry >> 12) & 0x0F;

            const uint32_t bytesPerTile = iint8_tbpp ? 64 : 32;
            uint32_t tileByteOffset = (rocketGraphicsState.bg[bgIndex].charBase * 16384) + (tileIndex * bytesPerTile);
            const uint8_t *tilePtr = rocketGraphicsState.bgVram + tileByteOffset;

            if (tileByteOffset + bytesPerTile > sizeof(rocketGraphicsState.bgVram)) continue;

            for (int y = 0; y < 8; y++) {
                int srcY = vFlip ? (7 - y) : y;
                for (int x = 0; x < 8; x++) {
                    int srcX = hFlip ? (7 - x) : x;

                    uint8_t colorIndex;
                    if (iint8_tbpp) {
                        colorIndex = tilePtr[srcY * 8 + srcX];
                    } else {
                        uint8_t byte = tilePtr[srcY * 4 + (srcX / 2)];
                        colorIndex = (srcX & 1) ? (byte >> 4) : (byte & 0x0F);
                    }

                    if (colorIndex == 0) continue; // Transparent

                    setPixel(tileX * 8 + x, tileY * 8 + y, paletteIndexToPixel(rocketGraphicsState.bgPalette, colorIndex, paletteBank, iint8_tbpp));
                }
            }
        }
    }
}

static uint8_t sampleObjTexturePixel(const uint8_t *baseTilePtr, int texX, int texY, int tilesPerRow, bool iint8_tbpp) {
    int tileX = texX / 8;
    int tileY = texY / 8;
    int inTileX = texX & 7;
    int inTileY = texY & 7;

    int tileIndex = tileY * tilesPerRow + tileX;

    if (iint8_tbpp) {
        const uint8_t *tilePtr = baseTilePtr + (tileIndex * 64);
        return tilePtr[inTileY * 8 + inTileX];
    }

    const uint8_t *tilePtr = baseTilePtr + (tileIndex * 32);
    uint8_t byte = tilePtr[inTileY * 4 + (inTileX / 2)];
    return inTileX & 1 ? byte >> 4 : byte & 0x0F;
}

void rocketRenderObjsForPriority(int priority) {
    const GXOamAttr *oamList = (const GXOamAttr *) rocketGraphicsState.oam;
    const GXOamAffine *affineList = (const GXOamAffine *) rocketGraphicsState.oam;

    for (int oamIdx = 127; oamIdx >= 0; oamIdx--) {
        const GXOamAttr *attr = &oamList[oamIdx];

        if (attr->rsMode == 2) {
            continue; // Sprite disabled
        }
        if (attr->priority != (uint32_t) priority) continue;
        if (attr->shape >= 3) continue;

        int width = sObjDimensions[attr->shape][attr->size][0];
        int height = sObjDimensions[attr->shape][attr->size][1];
        bool iint8_tbpp = (attr->colorMode != 0);

        // Assuming GX_OBJVRAMMODE_CHAR_1D_32K
        uint32_t baseByteOffset = attr->charNo * 32;
        if (baseByteOffset >= sizeof(rocketGraphicsState.objVram)) continue;

        const uint8_t *baseTilePtr = rocketGraphicsState.objVram + baseByteOffset;
        int tilesPerRow = width / 8;

        // Signed wrap-around screen coordinates
        int posX = attr->x >= 256 ? (int) attr->x - 512 : (int) attr->x; // X is 9-bit (0..511)
        int posY = attr->y >= 192 ? (int) attr->y - 256 : (int) attr->y; // Y is 8-bit (0..255)

        bool isAffine = (attr->rsMode & 1) != 0;
        bool isDoubleSize = (attr->rsMode == 3);

        if (!isAffine) {
            for (int y = 0; y < height; y++) {
                int dstY = posY + y;
                if ((uint32_t) dstY >= ROCKET_DISPLAY_HEIGHT) continue;

                int srcY = attr->flipV ? (height - 1 - y) : y;

                for (int x = 0; x < width; x++) {
                    int dstX = posX + x;
                    if ((uint32_t) dstX >= ROCKET_DISPLAY_WIDTH) continue;

                    int srcX = attr->flipH ? (width - 1 - x) : x;

                    uint8_t colorIndex = sampleObjTexturePixel(baseTilePtr, srcX, srcY, tilesPerRow, iint8_tbpp);
                    if (colorIndex == 0) continue;

                    setPixel(dstX, dstY, paletteIndexToPixel(rocketGraphicsState.objPalette, colorIndex, attr->cParam, iint8_tbpp));
                }
            }
        } else {
            const GXOamAffine *aff = &affineList[attr->rsParam];
            int16_t pa = aff->PA;
            int16_t pb = aff->PB;
            int16_t pc = aff->PC;
            int16_t pd = aff->PD;

            int boxW = isDoubleSize ? (width * 2) : width;
            int boxH = isDoubleSize ? (height * 2) : height;
            int halfBoxW = boxW / 2;
            int halfBoxH = boxH / 2;
            int halfTexW = width / 2;
            int halfTexH = height / 2;

            for (int y = 0; y < boxH; y++) {
                int dstY = posY + y;
                if ((uint32_t) dstY >= ROCKET_DISPLAY_HEIGHT) continue;

                int dy = y - halfBoxH;

                for (int x = 0; x < boxW; x++) {
                    int dstX = posX + x;
                    if ((uint32_t) dstX >= ROCKET_DISPLAY_WIDTH) continue;

                    int dx = x - halfBoxW;

                    // Inverse texture mapping around sprite center
                    // Those are in 8.8FP
                    int texX = ((pa * dx + pb * dy) >> 8) + halfTexW;
                    int texY = ((pc * dx + pd * dy) >> 8) + halfTexH;

                    if ((uint32_t) texX >= (uint32_t) width || (uint32_t) texY >= (uint32_t) height) continue;

                    uint8_t colorIndex = sampleObjTexturePixel(baseTilePtr, texX, texY, tilesPerRow, iint8_tbpp);
                    if (colorIndex == 0) continue;

                    setPixel(dstX, dstY, paletteIndexToPixel(rocketGraphicsState.objPalette, colorIndex, attr->cParam, iint8_tbpp));
                }
            }
        }
    }
}


void rocketRenderFrame() {
    // Clear the frame
    for (int i = 0; i < ROCKET_DISPLAY_WIDTH * ROCKET_DISPLAY_HEIGHT; ++i) {
        rocketFramebuffer[i] = rgbToPixel(0, 0, 0);
    }

    for (int priority = 3; priority >= 0; priority--) {
        for (int bgInd = 3; bgInd >= 0; bgInd--) {
            if (rocketGraphicsState.bg[bgInd].priority == priority) {
                if (rocketGraphicsState.visiblePlanes & (1 << bgInd)) {
                    rocketRenderBg(bgInd);
                }
            }
        }
        if (rocketGraphicsState.visiblePlanes & GX_PLANEMASK_OBJ) {
            rocketRenderObjsForPriority(priority);
        }
    }
}
