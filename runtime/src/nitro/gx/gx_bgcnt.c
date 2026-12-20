#include <nitro/gx/gx_bgcnt.h>

#include "core/rocket/rocket_state.h"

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

void G2S_SetBlendAlpha(int plane1, int plane2, int ev1, int ev2) {
    // Nothing here
    // Only gets called from unused tasks
    // PoketchGraphics_UnusedTask_3 and PoketchGraphics_UnusedTask_4
}
