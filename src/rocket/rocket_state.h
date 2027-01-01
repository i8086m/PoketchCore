#pragma once

// SCR Block is 2 KiB
#define ROCKET_VRAM_SCR_ADDR(baseInd, offset)  ((size_t)(baseInd) * 0x800  + (size_t)(offset))
// CHR Block is 16 KiB
#define ROCKET_VRAM_CHAR_ADDR(baseInd, offset) ((size_t)(baseInd) * 0x4000 + (size_t)(offset))

#define ROCKET_SIZE_VRAM_BG 0x8000 // 32 KiB
#define ROCKET_SIZE_VRAM_OBJ 0x4000 // 16 KiB
#define ROCKET_SIZE_PLT 0x200 // 0.5 KiB
#define ROCKET_SIZE_OAM 0x400 // 1 KiB

typedef struct RocketBgState {
    int priority;
    int screenBase;
    int charBase;
    int hOffset;
    int vOffset;
    bool mosaic;
} RocketBgState;

typedef struct RocketGraphicsState {
    RocketBgState bg[4];
    uint8_t bgVram[ROCKET_SIZE_VRAM_BG];
    uint8_t objVram[ROCKET_SIZE_VRAM_OBJ];
    uint8_t bgPalette[ROCKET_SIZE_PLT];
    uint8_t objPalette[ROCKET_SIZE_PLT];
    uint8_t oam[ROCKET_SIZE_OAM];
    int visiblePlanes;
    int bgMosaicH;
    int bgMosaicV;
    int objMosaicH;
    int objMosaicV;
} RocketGraphicsState;

extern RocketGraphicsState rocketGraphicsState;
