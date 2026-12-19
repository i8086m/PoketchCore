#pragma once


typedef enum {
    GX_VRAM_A = 0x0001,
    GX_VRAM_B = 0x0002,
    GX_VRAM_C = 0x0004,
    GX_VRAM_D = 0x0008,
    GX_VRAM_E = 0x0010,
    GX_VRAM_F = 0x0020,
    GX_VRAM_G = 0x0040,
    GX_VRAM_H = 0x0080,
    GX_VRAM_I = 0x0100,
    GX_VRAM_ALL = 0x01ff
} GXVRam;

typedef enum {
    GX_VRAM_SUB_BG_NONE = 0x0000,
    GX_VRAM_SUB_BG_128_C = GX_VRAM_C,
    GX_VRAM_SUB_BG_32_H = GX_VRAM_H,
    GX_VRAM_SUB_BG_48_HI = GX_VRAM_H | GX_VRAM_I
} GXVRamSubBG;

typedef enum {
    GX_VRAM_SUB_OBJ_NONE = 0x0000,
    GX_VRAM_SUB_OBJ_128_D = GX_VRAM_D,
    GX_VRAM_SUB_OBJ_16_I = GX_VRAM_I
} GXVRamSubOBJ;


void GX_SetBankForSubBG(GXVRamSubBG sub_bg);

void GX_SetBankForSubOBJ(GXVRamSubOBJ sub_obj);

void GX_LoadBGPltt(const void *pSrc, u32 offset, u32 szByte);

void GX_LoadOBJPltt(const void *pSrc, u32 offset, u32 szByte);

void GX_LoadOBJ(const void *pSrc, u32 offset, u32 szByte);

void GX_BeginLoadBGExtPltt();

void GX_LoadBGExtPltt(const void *pSrc, u32 destSlotAddr, u32 szByte);

void GX_EndLoadBGExtPltt();

void GX_BeginLoadOBJExtPltt();

void GX_LoadOBJExtPltt(const void *pSrc, u32 destSlotAddr, u32 szByte);

void GX_EndLoadOBJExtPltt();

void GXS_LoadBGPltt(const void *pSrc, u32 offset, u32 szByte);

void GXS_LoadOBJPltt(const void *pSrc, u32 offset, u32 szByte);

void GXS_LoadOBJ(const void *pSrc, u32 offset, u32 szByte);

void GXS_LoadBG0Scr(const void *pSrc, u32 offset, u32 szByte);

void GXS_LoadBG1Scr(const void *pSrc, u32 offset, u32 szByte);

void GXS_LoadBG2Scr(const void *pSrc, u32 offset, u32 szByte);

void GXS_LoadBG3Scr(const void *pSrc, u32 offset, u32 szByte);

void GXS_LoadBG0Char(const void *pSrc, u32 offset, u32 szByte);

void GXS_LoadBG1Char(const void *pSrc, u32 offset, u32 szByte);

void GXS_LoadBG2Char(const void *pSrc, u32 offset, u32 szByte);

void GXS_LoadBG3Char(const void *pSrc, u32 offset, u32 szByte);

void GXS_BeginLoadBGExtPltt();

void GXS_LoadBGExtPltt(const void *pSrc, u32 destSlotAddr, u32 szByte);

void GXS_EndLoadBGExtPltt();

void GXS_BeginLoadOBJExtPltt();

void GXS_LoadOBJExtPltt(const void *pSrc, u32 destSlotAddr, u32 szByte);

void GXS_EndLoadOBJExtPltt();
