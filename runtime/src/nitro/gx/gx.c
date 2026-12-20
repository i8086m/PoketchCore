#include <nitro/gx/gx.h>
#include "core/rocket/rocket_state.h"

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

void G2S_BG0Mosaic(BOOL enable) {
    rocketGraphicsState.bg[0].mosaic = enable;
}

void G2S_BG1Mosaic(BOOL enable) {
    rocketGraphicsState.bg[1].mosaic = enable;
}

void G2S_BG2Mosaic(BOOL enable) {
    rocketGraphicsState.bg[2].mosaic = enable;
}

void G2S_BG3Mosaic(BOOL enable) {
    rocketGraphicsState.bg[3].mosaic = enable;
}

void GXS_SetVisiblePlane(int plane) {
    rocketGraphicsState.visiblePlanes = plane;
}

GXSDispCnt GXS_GetDispCnt() {
    static GXSDispCnt sDispCnt = {0};
    sDispCnt.visiblePlane = rocketGraphicsState.visiblePlanes;
    return sDispCnt;
}

void GX_SetBankForSubBG(GXVRamSubBG sub_bg) {
    // Nothing here
    // Always GX_VRAM_SUB_BG_32_H
}

void GX_SetBankForSubOBJ(GXVRamSubOBJ sub_obj) {
    // Nothing here
    // Always GX_VRAM_SUB_OBJ_16_I
}

void GXS_SetGraphicsMode(GXBGMode bgMode) {
    // Nothing here
    // Always GX_BGMODE_0
}

void GXS_SetVisibleWnd(GXWndMask window) {
    // Nothing here
    // Always GX_WNDMASK_NONE
}

void GXS_SetOBJVRamModeChar(GXOBJVRamModeChar mode) {
    // Nothing here
    // Always GX_OBJVRAMMODE_CHAR_1D_32K
}
