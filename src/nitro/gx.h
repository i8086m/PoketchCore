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

typedef enum GXBackground {
    GX_BG0,
    GX_BG1,
    GX_BG2,
    GX_BG3,
} GXBackground;

void GX_SetBGControl(GXBackground bg, GXBGScrBase screenBase, GXBGCharBase charBase);

void GX_SetBGPriority(GXBackground bg, int priority);

void GX_SetBGOffset(GXBackground bg, int hOffset, int vOffset);

void GX_SetBGMosaicSize(int hSize, int vSize);

void GX_SetOBJMosaicSize(int hSize, int vSize);

void GX_BGMosaic(GXBackground bg, bool enable);

void GX_SetVisiblePlane(int plane);

int GX_GetVisiblePlane();

void GX_LoadBGPltt(const void *pSrc, uint32_t offset, uint32_t szByte);

void GX_LoadOBJPltt(const void *pSrc, uint32_t offset, uint32_t szByte);

void GX_LoadOBJ(const void *pSrc, uint32_t offset, uint32_t szByte);

void GX_LoadBGScr(GXBackground bg, const void *pSrc, uint32_t offset, uint32_t szByte);

void GX_LoadBGChar(GXBackground bg, const void *pSrc, uint32_t offset, uint32_t szByte);

void GX_LoadOAM(const void *pSrc, uint32_t offset, uint32_t szByte);
