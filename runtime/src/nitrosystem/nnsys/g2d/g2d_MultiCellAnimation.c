#include <nnsys/g2d/g2d_MultiCellAnimation.h>


void NNS_G2dSetAnimSequenceToMCAnimation(NNSG2dMultiCellAnimation *pMultiCellAnim, const NNSG2dMultiCellAnimSequence *pAnimSeq) {
}


u16 NNS_G2dGetMCBankNumNodesRequired(const NNSG2dMultiCellDataBank *pMultiCellDataBank) {
    return (u16){0};
}


void NNS_G2dTickMCAnimation(NNSG2dMultiCellAnimation *pMultiCellAnim, fx32 frames) {
}

void NNS_G2dSetMCAnimationCurrentFrame(NNSG2dMultiCellAnimation *pMultiCellAnim, u16 frameIndex) {
}


void NNS_G2dInitMCAnimation(NNSG2dMultiCellAnimation *pMultiCellAnim, NNSG2dNode *pNodeArray, NNSG2dCellAnimation *pCellAnim, u16 numNode,
                            const NNSG2dCellAnimBankData *pAnimBank, const NNSG2dCellDataBank *pCellDataBank,
                            const NNSG2dMultiCellDataBank *pMultiCellDataBank) {
}
