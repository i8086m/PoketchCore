#include "core/rocket/rocket.h"

#include <stdio.h>

#include "core/rocket/rocket_state.h"
#include "gx/gx.h"

uint32_t rocketFramebuffer[ROCKET_DISPLAY_WIDTH * ROCKET_DISPLAY_HEIGHT];


static uint32_t rgbToPixel(uint8_t r, uint8_t g, uint8_t b) {
    return (r << 16) | (g << 8) | b;
}

static uint32_t rgb555IndexToPixel(uint8_t index, uint8_t paletteBank) {
    if (index == 0) return 0x00000000;

    const uint16_t *pal16 = (const uint16_t *) rocketGraphicsState.bgPalette;
    uint16_t color = pal16[paletteBank * 16 + index];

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
    if (rocketGraphicsState.bg[bgIndex].colorMode != 0 || rocketGraphicsState.bg[bgIndex].screenSize != GX_BG_SCRSIZE_TEXT_256x256) {
        printf("Yana kanji!!!!!!!!!!!!\n");
    }

    const uint16_t *screenMap = (const uint16_t *) (rocketGraphicsState.bgVram + (rocketGraphicsState.bg[bgIndex].screenBase * 2048));

    // Assuming GX_BG_COLORMODE_16 and GX_BG_SCRSIZE_TEXT_256x256
    for (int tileY = 0; tileY < 32; tileY++) {
        for (int tileX = 0; tileX < 32; tileX++) {
            uint16_t entry = screenMap[tileY * 32 + tileX];

            uint16_t tileIndex = entry & 0x03FF;
            bool hFlip = (entry >> 10) & 0x1;
            bool vFlip = (entry >> 11) & 0x1;
            uint8_t paletteBank = (entry >> 12) & 0x0F;

            const uint32_t bytesPerTile = 32; // Assuming 4bbp
            uint32_t tileByteOffset = (rocketGraphicsState.bg[bgIndex].charBase * 16384) + (tileIndex * bytesPerTile);
            const uint8_t *tilePtr = rocketGraphicsState.bgVram + tileByteOffset;

            for (int y = 0; y < 8; y++) {
                int srcY = vFlip ? (7 - y) : y;
                for (int x = 0; x < 8; x++) {
                    int srcX = hFlip ? (7 - x) : x;

                    uint8_t byte = tilePtr[srcY * 4 + (srcX / 2)];
                    uint8_t colorIndex = (srcX & 1) ? (byte >> 4) : (byte & 0x0F);

                    if (colorIndex == 0) continue; // Transparent

                    setPixel(tileX * 8 + x, tileY * 8 + y, rgb555IndexToPixel(colorIndex, paletteBank));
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

    // Because who cares about bg.priority right??
    if (rocketGraphicsState.visiblePlanes & GX_PLANEMASK_BG0) {
        rocketRenderBg(0);
    }
    if (rocketGraphicsState.visiblePlanes & GX_PLANEMASK_BG1) {
        rocketRenderBg(1);
    }
    if (rocketGraphicsState.visiblePlanes & GX_PLANEMASK_BG2) {
        rocketRenderBg(2);
    }
    if (rocketGraphicsState.visiblePlanes & GX_PLANEMASK_BG3) {
        rocketRenderBg(3);
    }
}
