#include "nitro/gx/g2_oam.h"

#include <string.h>

#include "core/rocket/rocket_state.h"
#include "fx.h"

void G2_SetOBJEffect(GXOamAttr *oam, GXOamEffect effect, int rsParam) {
    if (GX_OAM_EFFECT_AFFINE != effect && GX_OAM_EFFECT_AFFINE_DOUBLE != effect) {
        oam->attr01 = ((oam->attr01 & ~(GX_OAM_ATTR01_RSENABLE_MASK | GX_OAM_ATTR01_RS_MASK)) | effect);
    } else {
        oam->attr01 = ((oam->attr01 & ~(GX_OAM_ATTR01_RSENABLE_MASK | GX_OAM_ATTR01_RS_MASK)) | effect | (rsParam << GX_OAM_ATTR01_RS_SHIFT));
    }
}


void G2_SetOBJPosition(GXOamAttr *oam, int x, int y) {
    oam->attr01 = ((oam->attr01 & ~(GX_OAM_ATTR01_Y_MASK | GX_OAM_ATTR01_X_MASK)) | (y & GX_OAM_ATTR01_Y_MASK) | (
                       (x & (GX_OAM_ATTR01_X_MASK >> GX_OAM_ATTR01_X_SHIFT)) << GX_OAM_ATTR01_X_SHIFT));
}

void G2_SetOBJAffine(GXOamAffine *oam, const MtxFx22 *mtx) {
    oam->PA = (s16) (mtx->_00 >> 4);
    oam->PB = (s16) (mtx->_01 >> 4);
    oam->PC = (s16) (mtx->_10 >> 4);
    oam->PD = (s16) (mtx->_11 >> 4);
}

void GXS_LoadOAM(const void *pSrc, u32 offset, u32 szByte) {
    if (offset + szByte <= sizeof(rocketGraphicsState.oam)) {
        memcpy(rocketGraphicsState.oam + offset, pSrc, szByte);
    }
}

GXOamEffect G2_GetOBJEffect(const GXOamAttr *oam) {
    GXOamEffect effect = (GXOamEffect) (oam->attr01 & GX_OAM_ATTR01_RSENABLE_MASK);

    if (effect == GX_OAM_EFFECT_AFFINE || effect == GX_OAM_EFFECT_AFFINE_DOUBLE) {
        return effect;
    }

    return (GXOamEffect) (effect | (oam->attr01 & GX_OAM_ATTR01_FLIP_MASK));
}
