
#pragma once

// SCR Block is 2KB
#define ROCKET_VRAM_SCR_ADDR(baseInd, offset)  ((size_t)(baseInd) * 0x800  + (size_t)(offset))
// CHR Block is 16KB
#define ROCKET_VRAM_CHAR_ADDR(baseInd, offset) ((size_t)(baseInd) * 0x4000 + (size_t)(offset))

typedef struct RocketBgState {
    int priority;
    int screenSize;
    int colorMode;
    int screenBase;
    int charBase;
    int hOffset;
    int vOffset;
    bool mosaic;
} RocketBgState;

typedef struct RocketGraphicsState {
    RocketBgState bg[4];
    u8 bgVram[32 * 1024];
    u8 objVram[16 * 1024];
    u8 bgPalette[512];
    u8 objPalette[512];
    u8 oam[1024];
    int visiblePlanes;
    int bgMosaicH;
    int bgMosaicV;
    int objMosaicH;
    int objMosaicV;
} RocketGraphicsState;

extern RocketGraphicsState rocketGraphicsState;
