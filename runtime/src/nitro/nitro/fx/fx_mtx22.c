#include <nitro/nitro/fx/fx_mtx22.h>

void MTX_Identity22(MtxFx22 *pDst) {
    if (pDst == nullptr) return;

    pDst->_00 = FX32_ONE;
    pDst->_01 = 0;
    pDst->_10 = 0;
    pDst->_11 = FX32_ONE;
}

void MTX_Rot22(MtxFx22 *pDst, const fx32 sinVal, const fx32 cosVal) {
    if (pDst == nullptr) return;

    pDst->_00 = cosVal;
    pDst->_01 = sinVal;
    pDst->_10 = -sinVal;
    pDst->_11 = cosVal;
}

void MTX_ScaleApply22(const MtxFx22 *pSrc, MtxFx22 *pDst, const fx32 x, const fx32 y) {
    if (pSrc == nullptr || pDst == nullptr) return;

    const fx32 m00 = FX_MulFunc(pSrc->_00, x);
    const fx32 m01 = FX_MulFunc(pSrc->_01, y);
    const fx32 m10 = FX_MulFunc(pSrc->_10, x);
    const fx32 m11 = FX_MulFunc(pSrc->_11, y);

    pDst->_00 = m00;
    pDst->_01 = m01;
    pDst->_10 = m10;
    pDst->_11 = m11;
}
