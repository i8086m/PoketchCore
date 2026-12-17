#include <nitro/g2d/g2d_CellAnimation.h>




void NNS_G2dTickCellAnimation(NNSG2dCellAnimation *pCellAnim, fx32 frames) {
}

u16 NNS_G2dMakeCellToOams(GXOamAttr *pDstOams, u16 numDstOam, const NNSG2dCellData *pCell, const MtxFx22 *pMtxSR, const NNSG2dFVec2 *pBaseTrans,
                          u16 affineIndex, BOOL bDoubleAffine) {
    return 0;
}

void NNS_G2dInitCellAnimation(NNSG2dCellAnimation *pCellAnim, const NNSG2dAnimSequence *pAnimSeq, const NNSG2dCellDataBank *pCellDataBank) {
}

const NNSG2dCellData *NNS_G2dGetCellAnimationCurrentCell(const NNSG2dCellAnimation *pCellAnim) {
    return pCellAnim->pCurrentCell;
}

NNSG2dAnimController *NNS_G2dGetCellAnimationAnimCtrl(NNSG2dCellAnimation *pCellAnim) {
    return &pCellAnim->animCtrl;
}


BOOL NNS_G2dIsAnimCtrlActive(const NNSG2dAnimController *pAnimCtrl) {
    return 0;
}
