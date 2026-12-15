#include <stdint.h>
#include <nitro/fx/fx_mtx22.h>


static fx32 fx_mul_round(fx32 a, fx32 b) {
    return (fx32)(((int64_t)a * (int64_t)b + (1 << 11)) >> 12);
}

void MTX_ScaleApply22(const MtxFx22 *pSrc, MtxFx22 *pDst, fx32 x, fx32 y) {
    pDst->_00 = fx_mul_round(pSrc->_00, x);
    pDst->_01 = fx_mul_round(pSrc->_01, x);
    pDst->_10 = fx_mul_round(pSrc->_10, y);
    pDst->_11 = fx_mul_round(pSrc->_11, y);
}

void MTX_Identity22_(MtxFx22 *pDst) {
    pDst->_00 = FX32_ONE;
    pDst->_01 = 0;
    pDst->_10 = 0;
    pDst->_11 = FX32_ONE;
}

void MTX_Rot22_(MtxFx22 *pDst, fx32 sinVal, fx32 cosVal) {
    pDst->_00 = cosVal;
    pDst->_01 = sinVal;
    pDst->_10 = -sinVal;
    pDst->_11 = cosVal;
}
