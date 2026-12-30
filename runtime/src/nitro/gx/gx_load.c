#include <stdio.h>
#include <string.h>
#include <nitro/gx/gx_load.h>

#include "core/rocket/rocket_state.h"


void GXS_LoadBGPltt(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgPalette[offset], pSrc, szByte);
}

void GXS_LoadOBJPltt(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.objPalette[offset], pSrc, szByte);
}

void GXS_LoadOBJ(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.objVram[offset], pSrc, szByte);
}

void GXS_LoadBG0Scr(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgVram[ROCKET_VRAM_SCR_ADDR(rocketGraphicsState.bg[0].screenBase, offset)], pSrc, szByte);
}

void GXS_LoadBG1Scr(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgVram[ROCKET_VRAM_SCR_ADDR(rocketGraphicsState.bg[1].screenBase, offset)], pSrc, szByte);
}

void GXS_LoadBG2Scr(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgVram[ROCKET_VRAM_SCR_ADDR(rocketGraphicsState.bg[2].screenBase, offset)], pSrc, szByte);
}

void GXS_LoadBG3Scr(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgVram[ROCKET_VRAM_SCR_ADDR(rocketGraphicsState.bg[3].screenBase, offset)], pSrc, szByte);
}

void GXS_LoadBG0Char(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgVram[ROCKET_VRAM_CHAR_ADDR(rocketGraphicsState.bg[0].charBase, offset)], pSrc, szByte);
}

void GXS_LoadBG1Char(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgVram[ROCKET_VRAM_CHAR_ADDR(rocketGraphicsState.bg[1].charBase, offset)], pSrc, szByte);
}

void GXS_LoadBG2Char(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgVram[ROCKET_VRAM_CHAR_ADDR(rocketGraphicsState.bg[2].charBase, offset)], pSrc, szByte);
}

void GXS_LoadBG3Char(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgVram[ROCKET_VRAM_CHAR_ADDR(rocketGraphicsState.bg[3].charBase, offset)], pSrc, szByte);
}
