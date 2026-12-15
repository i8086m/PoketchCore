#include <nitro/nitro/gx/gx_bgcnt.h>

GXBg01Control G2_GetBG0Control() {
    GXBg01Control cnt = {0};
    return cnt;
}

GXBg01Control G2_GetBG1Control() {
    GXBg01Control cnt = {0};
    return cnt;
}

GXBg23ControlText G2_GetBG2ControlText() {
    GXBg23ControlText cnt = {0};
    return cnt;
}

GXBg23ControlAffine G2_GetBG2ControlAffine() {
    GXBg23ControlAffine cnt = {0};
    return cnt;
}

GXBg23ControlAffine G2S_GetBG3ControlAffine() {
    GXBg23ControlAffine cnt = {0};
    return cnt;
}

GXBg23Control256x16Pltt G2_GetBG2Control256x16Pltt() {
    GXBg23Control256x16Pltt cnt = {0};
    return cnt;
}

GXBg23ControlText G2_GetBG3ControlText() {
    GXBg23ControlText cnt = {0};
    return cnt;
}

GXBg23ControlAffine G2_GetBG3ControlAffine() {
    GXBg23ControlAffine cnt = {0};
    return cnt;
}

GXBg23ControlText G2S_GetBG3ControlText() {
    GXBg23ControlText cnt = {0};
    return cnt;
}

GXBg23Control256x16Pltt G2S_GetBG3Control256x16Pltt() {
    GXBg23Control256x16Pltt cnt = {0};
    return cnt;
}

GXBg23Control256x16Pltt G2_GetBG3Control256x16Pltt() {
    GXBg23Control256x16Pltt cnt = {0};
    return cnt;
}

GXBg23ControlAffine G2S_GetBG2ControlAffine() {
    GXBg23ControlAffine cnt = {0};
    return cnt;
}

GXBg01Control G2S_GetBG1Control() {
    GXBg01Control cnt = {0};
    return cnt;
}

GXBg23Control256x16Pltt G2S_GetBG2Control256x16Pltt() {
    GXBg23Control256x16Pltt cnt = {0};
    return cnt;
}

GXBg01Control G2S_GetBG0Control() {
    GXBg01Control cnt = {0};
    return cnt;
}

GXBg23ControlText G2S_GetBG2ControlText() {
    GXBg23ControlText cnt = {0};
    return cnt;
}

void G2_SetBG0Offset(int hOffset, int vOffset) {
}

void G2_SetBG1Offset(int hOffset, int vOffset) {
}

void G2_SetBG2Offset(int hOffset, int vOffset) {
}

void G2_SetBG3Offset(int hOffset, int vOffset) {
}

void G2_SetBG2Affine(const MtxFx22 *mtx, int centerX, int centerY, int x1, int y1) {
}

void G2_SetBG3Affine(const MtxFx22 *mtx, int centerX, int centerY, int x1, int y1) {
}

void G2_SetWnd0InsidePlane(int wnd, BOOL effect) {
}

void G2_SetWnd1InsidePlane(int wnd, BOOL effect) {
}

void G2_SetWndOutsidePlane(int wnd, BOOL effect) {
}

void G2_SetWndOBJInsidePlane(int wnd, BOOL effect) {
}

void G2_SetWnd0Position(int x1, int y1, int x2, int y2) {
}

void G2_SetWnd1Position(int x1, int y1, int x2, int y2) {
}

void G2_SetBGMosaicSize(int hSize, int vSize) {
}

void G2_SetOBJMosaicSize(int hSize, int vSize) {
}

void G2_BlendNone() {
}

void G2_SetBlendAlpha(int plane1, int plane2, int ev1, int ev2) {
}

void G2_SetBlendBrightness(int plane, int brightness) {
}

void G2_SetBlendBrightnessExt(int plane1, int plane2, int ev1, int ev2, int brightness) {
}

void G2_ChangeBlendAlpha(int ev1, int ev2) {
}

void G2_ChangeBlendBrightness(int brightness) {
}

void G2S_SetBG0Offset(int hOffset, int vOffset) {
}

void G2S_SetBG1Offset(int hOffset, int vOffset) {
}

void G2S_SetBG2Offset(int hOffset, int vOffset) {
}

void G2S_SetBG3Offset(int hOffset, int vOffset) {
}

void G2S_SetBG2Affine(const MtxFx22 *mtx, int centerX, int centerY, int x1, int y1) {
}

void G2S_SetBG3Affine(const MtxFx22 *mtx, int centerX, int centerY, int x1, int y1) {
}

void G2S_SetWnd0InsidePlane(int wnd, BOOL effect) {
}

void G2S_SetWnd1InsidePlane(int wnd, BOOL effect) {
}

void G2S_SetWndOutsidePlane(int wnd, BOOL effect) {
}

void G2S_SetWndOBJInsidePlane(int wnd, BOOL effect) {
}

void G2S_SetWnd0Position(int x1, int y1, int x2, int y2) {
}

void G2S_SetWnd1Position(int x1, int y1, int x2, int y2) {
}

void G2S_SetBGMosaicSize(int hSize, int vSize) {
}

void G2S_SetOBJMosaicSize(int hSize, int vSize) {
}

void G2S_BlendNone() {
}

void G2S_SetBlendAlpha(int plane1, int plane2, int ev1, int ev2) {
}

void G2S_SetBlendBrightness(int plane, int brightness) {
}

void G2S_SetBlendBrightnessExt(int plane1, int plane2, int ev1, int ev2, int brightness) {
}

void G2S_ChangeBlendAlpha(int ev1, int ev2) {
}

void G2S_ChangeBlendBrightness(int brightness) {
}

void G2x_SetBGyAffine_(u32 addr, const MtxFx22 *mtx, int centerX, int centerY, int x1, int y1) {
}

void G2x_SetBlendAlpha_(u32 addr, int plane1, int plane2, int ev1, int ev2) {
}

void G2x_SetBlendBrightness_(u32 addr, int plane, int brightness) {
}

void G2x_SetBlendBrightnessExt_(u32 addr, int plane1, int plane2, int ev1, int ev2, int brightness) {
}

void G2x_ChangeBlendBrightness_(u32 addr, int brightness) {
}
