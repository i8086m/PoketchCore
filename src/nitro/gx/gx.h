#pragma once

#define TILE_HEIGHT_PIXELS 8
#define TILE_WIDTH_PIXELS  8

#define TILE_SIZE_4BPP (TILE_HEIGHT_PIXELS * TILE_WIDTH_PIXELS / 2)

#define BG_TILE_FLIP_H (1 << 10)
#define BG_TILE_FLIP_V (1 << 11)

#define SLOTS_PER_PALETTE      16
#define PALETTE_SIZE           (SLOTS_PER_PALETTE)
#define PALETTE_SIZE_EXT       (SLOTS_PER_PALETTE * 16)
#define PALETTE_SIZE_BYTES     (PALETTE_SIZE * sizeof(uint16_t))
#define PALETTE_SIZE_EXT_BYTES (PALETTE_SIZE_EXT * sizeof(uint16_t))
#define PLTT_OFFSET(i)         ((i) * PALETTE_SIZE_BYTES)

#define GX_RGB_R_SHIFT            (0)
#define GX_RGB_R_MASK             (0x001f)
#define GX_RGB_G_SHIFT            (5)
#define GX_RGB_G_MASK             (0x03e0)
#define GX_RGB_B_SHIFT            (10)
#define GX_RGB_B_MASK             (0x7c00)

typedef enum {
    GX_BG_SCRBASE_0x6000 = 12, // 24-26 KiB
    GX_BG_SCRBASE_0x6800 = 13, // 26-28 KiB
    GX_BG_SCRBASE_0x7000 = 14, // 28-30 KiB
    GX_BG_SCRBASE_0x7800 = 15, // 30-32 KiB
} GXBGScrBase;

typedef enum {
    GX_BG_CHARBASE_0x00000 = 0, // 0-16 KiB
    GX_BG_CHARBASE_0x04000 = 1, // 16-32 KiB
} GXBGCharBase;

typedef enum {
    GX_PLANEMASK_NONE = 0,
    GX_PLANEMASK_BG0 = (1 << 0),
    GX_PLANEMASK_BG1 = (1 << 1),
    GX_PLANEMASK_BG2 = (1 << 2),
    GX_PLANEMASK_BG3 = (1 << 3),
    GX_PLANEMASK_OBJ = (1 << 4),
    GX_PLANEMASK_ALL = GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ,
} GXPlaneMask;

void G2S_SetBG0Control(GXBGScrBase screenBase, GXBGCharBase charBase);

void G2S_SetBG1Control(GXBGScrBase screenBase, GXBGCharBase charBase);

void G2S_SetBG2Control(GXBGScrBase screenBase, GXBGCharBase charBase);

void G2S_SetBG3Control(GXBGScrBase screenBase, GXBGCharBase charBase);

void G2S_SetBG0Priority(int priority);

void G2S_SetBG1Priority(int priority);

void G2S_SetBG2Priority(int priority);

void G2S_SetBG3Priority(int priority);

void G2S_SetBG0Offset(int hOffset, int vOffset);

void G2S_SetBG1Offset(int hOffset, int vOffset);

void G2S_SetBG2Offset(int hOffset, int vOffset);

void G2S_SetBG3Offset(int hOffset, int vOffset);

void G2S_SetBGMosaicSize(int hSize, int vSize);

void G2S_SetOBJMosaicSize(int hSize, int vSize);

void G2S_BG0Mosaic(bool enable);

void G2S_BG1Mosaic(bool enable);

void G2S_BG2Mosaic(bool enable);

void G2S_BG3Mosaic(bool enable);

void GXS_SetVisiblePlane(int plane);

int GXS_GetVisiblePlane();
