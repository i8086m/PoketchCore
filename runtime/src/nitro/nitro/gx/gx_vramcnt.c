#include <nitro/gx/gx_vramcnt.h>


void GX_SetBankForBG(GXVRamBG bg) {
}


void GX_SetBankForOBJ(GXVRamOBJ obj) {
}


void GX_SetBankForBGExtPltt(GXVRamBGExtPltt bgExtPltt) {
}


void GX_SetBankForOBJExtPltt(GXVRamOBJExtPltt objExtPltt) {
}


void GX_SetBankForTex(GXVRamTex tex) {
}


void GX_SetBankForTexPltt(GXVRamTexPltt texPltt) {
}


GXVRamBG GX_ResetBankForBG() {
    return (GXVRamBG){0};
}

GXVRamOBJ GX_ResetBankForOBJ() {
    return (GXVRamOBJ){0};
}

GXVRamBGExtPltt GX_ResetBankForBGExtPltt() {
    return (GXVRamBGExtPltt){0};
}

GXVRamOBJExtPltt GX_ResetBankForOBJExtPltt() {
    return (GXVRamOBJExtPltt){0};
}

GXVRamTex GX_ResetBankForTex() {
    return (GXVRamTex){0};
}

GXVRamTexPltt GX_ResetBankForTexPltt() {
    return (GXVRamTexPltt){0};
}


void GX_SetBankForSubBG(GXVRamSubBG sub_bg) {
}


void GX_SetBankForSubOBJ(GXVRamSubOBJ sub_obj) {
}


void GX_SetBankForSubBGExtPltt(GXVRamSubBGExtPltt sub_bgExtPltt) {
}


void GX_SetBankForSubOBJExtPltt(GXVRamSubOBJExtPltt sub_objExtPltt) {
}


GXVRamSubBG GX_ResetBankForSubBG() {
    return (GXVRamSubBG){0};
}

GXVRamSubOBJ GX_ResetBankForSubOBJ() {
    return (GXVRamSubOBJ){0};
}

GXVRamSubBGExtPltt GX_ResetBankForSubBGExtPltt() {
    return (GXVRamSubBGExtPltt){0};
}

GXVRamSubOBJExtPltt GX_ResetBankForSubOBJExtPltt() {
    return (GXVRamSubOBJExtPltt){0};
}


void GX_SetBankForLCDC(int lcdc) {
}


GXVRamLCDC GX_DisableBankForLCDC() {
    return (GXVRamLCDC){0};
}
