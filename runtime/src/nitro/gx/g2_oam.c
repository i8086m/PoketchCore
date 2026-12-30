#include "nitro/gx/g2_oam.h"

#include <string.h>
#include <math.h>
#include <limits.h>

#include "core/rocket/rocket_state.h"
#include "vec_math.h"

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

static int16_t affine_coefficient(float value) {
    float scaled = value * 256.0f;
    if (scaled >= INT16_MAX) return INT16_MAX;
    if (scaled <= INT16_MIN) return INT16_MIN;
    if (!isfinite(scaled)) return 0;
    return (int16_t)roundf(scaled);
}

void G2_SetOBJAffine(GXOamAffine *oam, const Mtx22 *mtx) {
    oam->PA = affine_coefficient(mtx->_00);
    oam->PB = affine_coefficient(mtx->_01);
    oam->PC = affine_coefficient(mtx->_10);
    oam->PD = affine_coefficient(mtx->_11);
}

void GXS_LoadOAM(const void *pSrc, uint32_t offset, uint32_t szByte) {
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
