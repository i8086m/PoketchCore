#include <nitro/gx/gx.h>
#include "rocket/rocket_state.h"

void G2S_SetBG0Control(GXBGScrBase screenBase, GXBGCharBase charBase) {
    rocketGraphicsState.bg[0].screenBase = screenBase;
    rocketGraphicsState.bg[0].charBase = charBase;
}

void G2S_SetBG1Control(GXBGScrBase screenBase, GXBGCharBase charBase) {
    rocketGraphicsState.bg[1].screenBase = screenBase;
    rocketGraphicsState.bg[1].charBase = charBase;
}

void G2S_SetBG2Control(GXBGScrBase screenBase, GXBGCharBase charBase) {
    rocketGraphicsState.bg[2].screenBase = screenBase;
    rocketGraphicsState.bg[2].charBase = charBase;
}

void G2S_SetBG3Control(GXBGScrBase screenBase, GXBGCharBase charBase) {
    rocketGraphicsState.bg[3].screenBase = screenBase;
    rocketGraphicsState.bg[3].charBase = charBase;
}

void G2S_SetBG0Priority(int priority) {
    rocketGraphicsState.bg[0].priority = priority;
}

void G2S_SetBG1Priority(int priority) {
    rocketGraphicsState.bg[1].priority = priority;
}

void G2S_SetBG2Priority(int priority) {
    rocketGraphicsState.bg[2].priority = priority;
}

void G2S_SetBG3Priority(int priority) {
    rocketGraphicsState.bg[3].priority = priority;
}

void G2S_SetBG0Offset(int hOffset, int vOffset) {
    rocketGraphicsState.bg[0].hOffset = hOffset;
    rocketGraphicsState.bg[0].vOffset = vOffset;
}

void G2S_SetBG1Offset(int hOffset, int vOffset) {
    rocketGraphicsState.bg[1].hOffset = hOffset;
    rocketGraphicsState.bg[1].vOffset = vOffset;
}

void G2S_SetBG2Offset(int hOffset, int vOffset) {
    rocketGraphicsState.bg[2].hOffset = hOffset;
    rocketGraphicsState.bg[2].vOffset = vOffset;
}

void G2S_SetBG3Offset(int hOffset, int vOffset) {
    rocketGraphicsState.bg[3].hOffset = hOffset;
    rocketGraphicsState.bg[3].vOffset = vOffset;
}

void G2S_SetBGMosaicSize(int hSize, int vSize) {
    rocketGraphicsState.bgMosaicH = hSize;
    rocketGraphicsState.bgMosaicV = vSize;
}

void G2S_SetOBJMosaicSize(int hSize, int vSize) {
    rocketGraphicsState.objMosaicH = hSize;
    rocketGraphicsState.objMosaicV = vSize;
}

void G2S_BG0Mosaic(bool enable) {
    rocketGraphicsState.bg[0].mosaic = enable;
}

void G2S_BG1Mosaic(bool enable) {
    rocketGraphicsState.bg[1].mosaic = enable;
}

void G2S_BG2Mosaic(bool enable) {
    rocketGraphicsState.bg[2].mosaic = enable;
}

void G2S_BG3Mosaic(bool enable) {
    rocketGraphicsState.bg[3].mosaic = enable;
}

void GXS_SetVisiblePlane(int plane) {
    rocketGraphicsState.visiblePlanes = plane;
}

int GXS_GetVisiblePlane() {
    return rocketGraphicsState.visiblePlanes;
}
