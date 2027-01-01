#include "gx.h"

#include <string.h>
#include "rocket/rocket_state.h"

void GX_SetBGControl(GXBackground bg, GXBGScrBase screenBase, GXBGCharBase charBase) {
    rocketGraphicsState.bg[bg].screenBase = screenBase;
    rocketGraphicsState.bg[bg].charBase = charBase;
}

void GX_SetBGPriority(GXBackground bg, int priority) {
    rocketGraphicsState.bg[bg].priority = priority;
}

void GX_SetBGOffset(GXBackground bg, int hOffset, int vOffset) {
    rocketGraphicsState.bg[bg].hOffset = hOffset;
    rocketGraphicsState.bg[bg].vOffset = vOffset;
}

void GX_SetBGMosaicSize(int hSize, int vSize) {
    rocketGraphicsState.bgMosaicH = hSize;
    rocketGraphicsState.bgMosaicV = vSize;
}

void GX_SetOBJMosaicSize(int hSize, int vSize) {
    rocketGraphicsState.objMosaicH = hSize;
    rocketGraphicsState.objMosaicV = vSize;
}

void GX_BGMosaic(GXBackground bg, bool enable) {
    rocketGraphicsState.bg[bg].mosaic = enable;
}

void GX_SetVisiblePlane(int plane) {
    rocketGraphicsState.visiblePlanes = plane;
}

int GX_GetVisiblePlane() {
    return rocketGraphicsState.visiblePlanes;
}

void GX_LoadBGPltt(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgPalette[offset], pSrc, szByte);
}

void GX_LoadOBJPltt(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.objPalette[offset], pSrc, szByte);
}

void GX_LoadOBJ(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.objVram[offset], pSrc, szByte);
}

void GX_LoadBGScr(GXBackground bg, const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgVram[ROCKET_VRAM_SCR_ADDR(rocketGraphicsState.bg[bg].screenBase, offset)], pSrc, szByte);
}

void GX_LoadBGChar(GXBackground bg, const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.bgVram[ROCKET_VRAM_CHAR_ADDR(rocketGraphicsState.bg[bg].charBase, offset)], pSrc, szByte);
}

void GX_LoadOAM(const void *pSrc, uint32_t offset, uint32_t szByte) {
    memcpy(&rocketGraphicsState.oam[offset], pSrc, szByte);
}
