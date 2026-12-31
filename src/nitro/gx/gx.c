#include <nitro/gx/gx.h>
#include "rocket/rocket_state.h"

void G2S_SetBG0Control(GXBGScrSizeText screenSize, GXBGColorMode colorMode, GXBGScrBase screenBase, GXBGCharBase charBase, GXBGExtPltt bgExtPltt) {
    rocketGraphicsState.bg[0].screenSize = screenSize;
    rocketGraphicsState.bg[0].colorMode = colorMode;
    rocketGraphicsState.bg[0].screenBase = screenBase;
    rocketGraphicsState.bg[0].charBase = charBase;
    // bgEtcPltt always GX_BG_EXTPLTT_01
}

void G2S_SetBG1Control(GXBGScrSizeText screenSize, GXBGColorMode colorMode, GXBGScrBase screenBase, GXBGCharBase charBase, GXBGExtPltt bgExtPltt) {
    rocketGraphicsState.bg[1].screenSize = screenSize;
    rocketGraphicsState.bg[1].colorMode = colorMode;
    rocketGraphicsState.bg[1].screenBase = screenBase;
    rocketGraphicsState.bg[1].charBase = charBase;
    // bgEtcPltt always GX_BG_EXTPLTT_01
}

void G2S_SetBG2ControlText(GXBGScrSizeText screenSize, GXBGColorMode colorMode, GXBGScrBase screenBase, GXBGCharBase charBase) {
    rocketGraphicsState.bg[2].screenSize = screenSize;
    rocketGraphicsState.bg[2].colorMode = colorMode;
    rocketGraphicsState.bg[2].screenBase = screenBase;
    rocketGraphicsState.bg[2].charBase = charBase;
}

void G2S_SetBG3ControlText(GXBGScrSizeText screenSize, GXBGColorMode colorMode, GXBGScrBase screenBase, GXBGCharBase charBase) {
    rocketGraphicsState.bg[3].screenSize = screenSize;
    rocketGraphicsState.bg[3].colorMode = colorMode;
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
