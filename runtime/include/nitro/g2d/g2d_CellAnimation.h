#pragma once

#include <nitro/g2d/fmt/g2d_SRTControl_data.h>

#include "fmt/g2d_Data.h"
#include "nitro/gx/g2_oam.h"


typedef NNSG2dAnimFrameData NNSG2dAnimFrame;
typedef NNSG2dAnimSequenceData NNSG2dAnimSequence;

typedef NNSG2dAnimSequence NNSG2dCellAnimSequence;
typedef NNSG2dAnimBankData NNSG2dCellAnimBankData;


typedef struct NNSG2dAnimController {
    const NNSG2dAnimFrame * pCurrent;
    const NNSG2dAnimFrame * pActiveCurrent;
    BOOL bReverse;
    BOOL bActive;
    fx32 currentTime;
    fx32 speed;
    NNSG2dAnimationPlayMode overriddenPlayMode;
    const NNSG2dAnimSequence * pAnimSequence;
    //NNSG2dAnimCallBackFunctor callbackFunctor;
} NNSG2dAnimController;


typedef struct NNSG2dCellAnimation {
    NNSG2dAnimController animCtrl;
    const NNSG2dCellData *pCurrentCell;
    const NNSG2dCellDataBank *pCellDataBank;
    u32 cellTransferStateHandle;
    NNSG2dSRTControl srtCtrl;
} NNSG2dCellAnimation;

BOOL NNS_G2dIsAnimCtrlActive(const NNSG2dAnimController *pAnimCtrl);

void NNS_G2dTickCellAnimation(NNSG2dCellAnimation *pCellAnim, fx32 frames);

u16 NNS_G2dMakeCellToOams(GXOamAttr *pDstOams, u16 numDstOam, const NNSG2dCellData *pCell, const MtxFx22 *pMtxSR, const NNSG2dFVec2 *pBaseTrans,
                          u16 affineIndex, BOOL bDoubleAffine);


const NNSG2dCellData *NNS_G2dGetCellAnimationCurrentCell(const NNSG2dCellAnimation *pCellAnim);

void NNS_G2dInitCellAnimation(NNSG2dCellAnimation *pCellAnim, const NNSG2dAnimSequence *pAnimSeq, const NNSG2dCellDataBank *pCellDataBank);

NNSG2dAnimController *NNS_G2dGetCellAnimationAnimCtrl(NNSG2dCellAnimation *pCellAnim);
