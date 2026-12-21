#include <math.h>
#include <nitro/g2d/g2d_CellAnimation.h>

#include "mi/memory.h"


const u16 NNSi_objSizeWTbl[3][4] = {{8, 16, 32, 64}, {16, 32, 32, 64}, {8, 8, 16, 32}};


const u16 NNSi_objSizeHTbl[3][4] = {{8, 16, 32, 64,}, {8, 8, 16, 32,}, {16, 32, 32, 64}};


#define GX_OAM_ATTR01_SHAPE_SHIFT                         14
#define GX_OAM_ATTR01_SIZE_SHIFT                          30
#define GX_OAM_ATTR01_SHAPE_MASK                          0x0000c000

#ifndef NNS_G2D_LIMIT_CELL_X_128
#define NNS_G2D_CELL_MAX_X                  255
#else
#define NNS_G2D_CELL_MAX_X                  127
#endif
#define NNS_G2D_CELL_MAX_Y                  127


#define NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE    (u32)0xFFFFFFFF
#define NNS_G2D_CELLBK_ATTR_CELLWITHBR      0x1

#define NNS_G2D_ANIMELEM_MASK                 0x00FF

typedef struct NNSG2dAnimDataSRT {
    u16 index;
    u16 rotZ;
    fx32 sx;
    fx32 sy;
    s16 px;
    s16 py;
} NNSG2dAnimDataSRT;

typedef enum NNS_G2D_VRAM_TYPE {
    NNS_G2D_VRAM_TYPE_3DMAIN = 0,
    NNS_G2D_VRAM_TYPE_2DMAIN = 1,
    NNS_G2D_VRAM_TYPE_2DSUB = 2,
    NNS_G2D_VRAM_TYPE_2DBOTH = 3,
    NNS_G2D_VRAM_TYPE_MAX = 3
} NNS_G2D_VRAM_TYPE;


typedef struct NNSG2dVRamLocation {
    u32 baseAddrOfVram[NNS_G2D_VRAM_TYPE_MAX];
} NNSG2dVRamLocation;


typedef struct NNSG2dCellTransferState {
    NNSG2dVRamLocation dstVramLocation;
    u32 szDst;
    const void *pSrcNCGR;
    const void *pSrcNCBR;
    u32 szSrcData;
    BOOL bActive;
    u32 bDrawn;
    u32 bTransferRequested;
    u32 srcOffset;
    u32 szByte;
} NNSG2dCellTransferState;

typedef enum NNSG2dAnimationElement {
    NNS_G2D_ANIMELEMENT_INDEX = 0x0,
    NNS_G2D_ANIMELEMENT_INDEX_SRT,
    NNS_G2D_ANIMELEMENT_INDEX_T,
    NNS_G2D_ANIMELEMENT_MAX
} NNSG2dAnimationElement;

typedef struct NNSG2dAnimDataT {
    u16 index;
    u16 pad_;
    s16 px;
    s16 py;
} NNSG2dAnimDataT;


typedef enum {
    GX_OAM_SHAPE_8x8 = (0 << GX_OAM_ATTR01_SHAPE_SHIFT) | (0 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_16x16 = (0 << GX_OAM_ATTR01_SHAPE_SHIFT) | (1 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_32x32 = (0 << GX_OAM_ATTR01_SHAPE_SHIFT) | (2 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_64x64 = (0 << GX_OAM_ATTR01_SHAPE_SHIFT) | (3 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_16x8 = (1 << GX_OAM_ATTR01_SHAPE_SHIFT) | (0 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_32x8 = (1 << GX_OAM_ATTR01_SHAPE_SHIFT) | (1 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_32x16 = (1 << GX_OAM_ATTR01_SHAPE_SHIFT) | (2 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_64x32 = (1 << GX_OAM_ATTR01_SHAPE_SHIFT) | (3 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_8x16 = (2 << GX_OAM_ATTR01_SHAPE_SHIFT) | (0 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_8x32 = (2 << GX_OAM_ATTR01_SHAPE_SHIFT) | (1 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_16x32 = (2 << GX_OAM_ATTR01_SHAPE_SHIFT) | (2 << GX_OAM_ATTR01_SIZE_SHIFT),
    GX_OAM_SHAPE_32x64 = (2 << GX_OAM_ATTR01_SHAPE_SHIFT) | (3 << GX_OAM_ATTR01_SIZE_SHIFT)
} GXOamShape;

static NNSG2dCellTransferState *s_pCellStateArray = NULL;


static BOOL NNS_G2dTickAnimCtrl(NNSG2dAnimController *pAnimCtrl, fx32 frames);


static void NNSi_G2dSrtcSetInitialValue(NNSG2dSRTControl *pCtrl) {
    MI_CpuFill16(&pCtrl->srtData, 0, sizeof(NNSG2dSRTData));

    pCtrl->srtData.scale.x = FX32_ONE;
    pCtrl->srtData.scale.y = FX32_ONE;
}

static void NNSi_G2dSrtcInitControl(NNSG2dSRTControl *pCtrl, NNSG2dSRTControlType type) {
    pCtrl->type = type;

    NNSi_G2dSrtcSetInitialValue(pCtrl);
}

static const NNSG2dAnimFrame *GetFrameLoopBegin_(const NNSG2dAnimSequence *pSequence) {
    return pSequence->pAnmFrameArray + pSequence->loopStartFrameIdx;
}


static BOOL IsAnimCtrlMovingForward_(const NNSG2dAnimController *pAnimCtrl) {
    return (pAnimCtrl->speed > 0) ^ (pAnimCtrl->bReverse) ? TRUE : FALSE;
}

static const NNSG2dAnimFrame *GetFrameEnd_(const NNSG2dAnimSequence *pSequence) {
    return pSequence->pAnmFrameArray + (pSequence->numFrames);
}

static BOOL ShouldAnmCtrlMoveNext_(NNSG2dAnimController *pAnimCtrl) {
    if (pAnimCtrl->bActive && (pAnimCtrl->currentTime >= FX32_ONE * (int) pAnimCtrl->pCurrent->frames)) {
        return TRUE;
    }

    return FALSE;
}


static void MoveNext_(NNSG2dAnimController *pAnimCtrl) {
    if (IsAnimCtrlMovingForward_(pAnimCtrl)) {
        pAnimCtrl->pCurrent++;
    } else {
        pAnimCtrl->pCurrent--;
    }
}

static BOOL IsReachStartEdge_(const NNSG2dAnimController *pAnimCtrl, const NNSG2dAnimFrame *pFrame) {
    return (pFrame <= (GetFrameLoopBegin_(pAnimCtrl->pAnimSequence) - 1)) ? TRUE : FALSE;
}


static NNSG2dAnimationPlayMode GetAnimationPlayMode_(const NNSG2dAnimController *pAnimCtrl) {
    if (pAnimCtrl->overriddenPlayMode != NNS_G2D_ANIMATIONPLAYMODE_INVALID) {
        return pAnimCtrl->overriddenPlayMode;
    }
    return pAnimCtrl->pAnimSequence->playMode;
}


static BOOL IsReachEdge_(const NNSG2dAnimController *pAnimCtrl, const NNSG2dAnimFrame *pFrame) {
    if (IsAnimCtrlMovingForward_(pAnimCtrl)) {
        return (pFrame >= GetFrameEnd_(pAnimCtrl->pAnimSequence)) ? TRUE : FALSE;
    }
    return IsReachStartEdge_(pAnimCtrl, pFrame);
}

static BOOL IsReversePlayAnim_(const NNSG2dAnimController *pAnimCtrl) {
    {
        const NNSG2dAnimationPlayMode playMode = GetAnimationPlayMode_(pAnimCtrl);

        return (playMode == NNS_G2D_ANIMATIONPLAYMODE_REVERSE || playMode == NNS_G2D_ANIMATIONPLAYMODE_REVERSE_LOOP) ? TRUE : FALSE;
    }
}

static BOOL IsLoopAnimSequence_(const NNSG2dAnimController *pAnimCtrl) {
    {
        const NNSG2dAnimationPlayMode playMode = GetAnimationPlayMode_(pAnimCtrl);

        return (playMode == NNS_G2D_ANIMATIONPLAYMODE_FORWARD_LOOP || playMode == NNS_G2D_ANIMATIONPLAYMODE_REVERSE_LOOP) ? TRUE : FALSE;
    }
}

static void NNS_G2dStopAnimCtrl(NNSG2dAnimController *pAnimCtrl) {
    pAnimCtrl->bActive = FALSE;
}


static void NNS_G2dResetAnimCtrlState(NNSG2dAnimController *pAnimCtrl) {
    if (IsAnimCtrlMovingForward_(pAnimCtrl)) {
        pAnimCtrl->pCurrent = GetFrameLoopBegin_(pAnimCtrl->pAnimSequence);
    } else {
        pAnimCtrl->pCurrent = GetFrameEnd_(pAnimCtrl->pAnimSequence) - 1;
    }

    pAnimCtrl->pActiveCurrent = pAnimCtrl->pCurrent;
    pAnimCtrl->currentTime = 0;

    NNS_G2dTickAnimCtrl(pAnimCtrl, 0);
}


static void SequenceEdgeHandleCommon_(NNSG2dAnimController *pAnimCtrl) {
    //if (pAnimCtrl->callbackFunctor.type == NNS_G2D_ANMCALLBACKTYPE_LAST_FRM) {
    //    (*pAnimCtrl->callbackFunctor.pFunc)(pAnimCtrl->callbackFunctor.param, pAnimCtrl->currentTime);
    //}

    if (!IsLoopAnimSequence_(pAnimCtrl)) {
        NNS_G2dStopAnimCtrl(pAnimCtrl);
    } else {
        NNS_G2dResetAnimCtrlState(pAnimCtrl);
    }
}


static void SequenceEdgeHandleReverse_(NNSG2dAnimController *pAnimCtrl) {
    pAnimCtrl->bReverse = pAnimCtrl->bReverse ^ TRUE;

    if (IsReachStartEdge_(pAnimCtrl, pAnimCtrl->pCurrent)) {
        SequenceEdgeHandleCommon_(pAnimCtrl);
    }
}

static void SequenceEdgeHandleNormal_(NNSG2dAnimController *pAnimCtrl) {
    SequenceEdgeHandleCommon_(pAnimCtrl);
}

static const NNSG2dAnimFrame *GetFrameBegin_(const NNSG2dAnimSequence *pSequence) {
    return pSequence->pAnmFrameArray;
}

static void ValidateAnimFrame_(NNSG2dAnimController *pAnimCtrl, const NNSG2dAnimFrame **pFrame) {
    if (*pFrame > GetFrameEnd_(pAnimCtrl->pAnimSequence) - 1) {
        *pFrame = GetFrameEnd_(pAnimCtrl->pAnimSequence) - 1;
    } else if (*pFrame < GetFrameBegin_(pAnimCtrl->pAnimSequence)) {
        *pFrame = GetFrameBegin_(pAnimCtrl->pAnimSequence);
    }
}

static void SequenceEdgeHandle_(NNSG2dAnimController *pAnimCtrl) {
    if (IsReversePlayAnim_(pAnimCtrl)) {
        SequenceEdgeHandleReverse_(pAnimCtrl);
    } else {
        SequenceEdgeHandleNormal_(pAnimCtrl);
    }
    ValidateAnimFrame_(pAnimCtrl, &pAnimCtrl->pCurrent);
}


static BOOL NNS_G2dTickAnimCtrl(NNSG2dAnimController *pAnimCtrl, fx32 frames) {
    BOOL bChangeFrame = FALSE;

    if (pAnimCtrl->bActive != TRUE) {
        return FALSE;
    }

    pAnimCtrl->currentTime += abs(FX_Mul(pAnimCtrl->speed, frames));

    while (ShouldAnmCtrlMoveNext_(pAnimCtrl)) {
        bChangeFrame = TRUE;

        pAnimCtrl->currentTime -= FX32_ONE * (int) pAnimCtrl->pCurrent->frames;
        MoveNext_(pAnimCtrl);

        if (IsReachEdge_(pAnimCtrl, pAnimCtrl->pCurrent)) {
            SequenceEdgeHandle_(pAnimCtrl);
        }

        if (pAnimCtrl->pCurrent->frames != 0) {
            pAnimCtrl->pActiveCurrent = pAnimCtrl->pCurrent;
        }

        //if (pAnimCtrl->callbackFunctor.type != NNS_G2D_ANMCALLBACKTYPE_NONE) {
        //    CallbackFuncHandling_(&pAnimCtrl->callbackFunctor, GetCurrentFrameIdx_(pAnimCtrl));
        //}
    }
    return bChangeFrame;
}


static void NNS_G2dBindAnimCtrl(NNSG2dAnimController *pAnimCtrl, const NNSG2dAnimSequence *pAnimSequence) {
    pAnimCtrl->pAnimSequence = pAnimSequence;

    NNS_G2dResetAnimCtrlState(pAnimCtrl);
}

static NNSG2dCellTransferState *GetValidCellTransferState_(u32 validHandle) {
    return &s_pCellStateArray[validHandle];
}

NNSG2dCellTransferState *NNSi_G2dGetCellTransferState(u32 handle) {
    return GetValidCellTransferState_(handle);
}


static void NNS_G2dSetCellTransferStateRequested(u32 handle, u32 srcOffset, u32 szByte) {
    NNSG2dCellTransferState *pState = NNSi_G2dGetCellTransferState(handle);


    pState->bTransferRequested = 0xFFFFFFFF;
    pState->srcOffset = srcOffset;
    pState->szByte = szByte;
}

BOOL NNSi_G2dCellBankHasBR(const NNSG2dCellDataBank *pCellBank) {
    return pCellBank->cellBankAttr & NNS_G2D_CELLBK_ATTR_CELLWITHBR;
}


const NNSG2dCellData *NNS_G2dGetCellDataByIdx(const NNSG2dCellDataBank *pCellData, u16 idx) {
    if (idx >= pCellData->numCells) {
        return NULL;
    }

    if (NNSi_G2dCellBankHasBR(pCellData)) {
        const NNSG2dCellDataWithBR *pCellBR = (const NNSG2dCellDataWithBR *) (pCellData->pCellDataArrayHead) + idx;
        return &pCellBR->cellData;
    } else {
        return pCellData->pCellDataArrayHead + idx;
    }
}

static BOOL NNS_G2dCellDataBankHasVramTransferData(const NNSG2dCellDataBank *pCellBank) {
    return pCellBank->pVramTransferData != NULL;
}

static void *NNS_G2dGetAnimCtrlCurrentElement(NNSG2dAnimController *pAnimCtrl) {
    return pAnimCtrl->pActiveCurrent->pContent;
}


static NNSG2dAnimationElement NNSi_G2dGetAnimSequenceElementType(u32 animType) {
    return (NNSG2dAnimationElement) (animType & NNS_G2D_ANIMELEM_MASK);
}


static void NNSi_G2dSrtcAffineFlagON(NNSG2dSRTControl *pSRT, u16 newFlag) {
    pSRT->srtData.SRT_EnableFlag |= (u16) newFlag;
}


static void NNSi_G2dSrtcSetTrans(NNSG2dSRTControl *pCtrl, s16 x, s16 y) {
    if (pCtrl->type == NNS_G2D_SRTCONTROLTYPE_SRT) {
        NNSi_G2dSrtcAffineFlagON(pCtrl, NNS_G2D_AFFINEENABLE_TRANS);
        pCtrl->srtData.trans.x = x;
        pCtrl->srtData.trans.y = y;
    }
}

static void NNSi_G2dSrtcSetSRTRotZ(NNSG2dSRTControl *pCtrl, u16 rotZ) {
    if (pCtrl->type == NNS_G2D_SRTCONTROLTYPE_SRT) {
        NNSi_G2dSrtcAffineFlagON(pCtrl, NNS_G2D_AFFINEENABLE_ROTATE);
        pCtrl->srtData.rotZ = rotZ;
    }
}

static void NNSi_G2dSrtcSetSRTScale(NNSG2dSRTControl *pCtrl, fx32 x, fx32 y) {
    if (pCtrl->type == NNS_G2D_SRTCONTROLTYPE_SRT) {
        NNSi_G2dSrtcAffineFlagON(pCtrl, NNS_G2D_AFFINEENABLE_SCALE);

        pCtrl->srtData.scale.x = x;
        pCtrl->srtData.scale.y = y;
    }
}

static BOOL NNSi_G2dIsCellAnimVramTransferHandleValid(const NNSG2dCellAnimation *pCellAnim) {
    return pCellAnim->cellTransferStateHandle != NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE;
}

static const NNSG2dCellVramTransferData *NNSi_G2dGetCellVramTransferData(const NNSG2dCellDataBank *pCellBank, u16 cellIdx) {
    const NNSG2dVramTransferData *pTransferData = pCellBank->pVramTransferData;
    return &pTransferData->pCellTransferDataArray[cellIdx];
}

static void ApplyCurrentAnimResult_(NNSG2dCellAnimation *pCellAnim) {
    const NNSG2dAnimDataSRT *pAnimResult = NULL;
    const NNSG2dCellDataBank *pCellBank = NULL;


    if (pCellAnim->animCtrl.pActiveCurrent->frames == 0) {
        return;
    }
    pAnimResult = (const NNSG2dAnimDataSRT *) NNS_G2dGetAnimCtrlCurrentElement(&pCellAnim->animCtrl);


    pAnimResult = (const NNSG2dAnimDataSRT *) NNS_G2dGetAnimCtrlCurrentElement(&pCellAnim->animCtrl);
    pCellBank = pCellAnim->pCellDataBank;

    pCellAnim->pCurrentCell = NNS_G2dGetCellDataByIdx(pCellBank, pAnimResult->index);

    {
        const NNSG2dAnimationElement elemType = NNSi_G2dGetAnimSequenceElementType(pCellAnim->animCtrl.pAnimSequence->animType);
        NNSi_G2dSrtcInitControl(&pCellAnim->srtCtrl, NNS_G2D_SRTCONTROLTYPE_SRT);

        if (elemType != NNS_G2D_ANIMELEMENT_INDEX) {
            if (elemType == NNS_G2D_ANIMELEMENT_INDEX_T) {
                const NNSG2dAnimDataT *pAnmResT = (const NNSG2dAnimDataT *) pAnimResult;
                NNSi_G2dSrtcSetTrans(&pCellAnim->srtCtrl, pAnmResT->px, pAnmResT->py);
            } else {
                NNSi_G2dSrtcSetSRTScale(&pCellAnim->srtCtrl, pAnimResult->sx, pAnimResult->sy);
                NNSi_G2dSrtcSetSRTRotZ(&pCellAnim->srtCtrl, pAnimResult->rotZ);
                NNSi_G2dSrtcSetTrans(&pCellAnim->srtCtrl, pAnimResult->px, pAnimResult->py);
            }
        }
    }

    if (NNS_G2dCellDataBankHasVramTransferData(pCellBank) && NNSi_G2dIsCellAnimVramTransferHandleValid(pCellAnim)) {
        const NNSG2dCellVramTransferData *pCellTransferData = NNSi_G2dGetCellVramTransferData(pCellBank, pAnimResult->index);

        NNS_G2dSetCellTransferStateRequested(pCellAnim->cellTransferStateHandle, pCellTransferData->srcDataOffset, pCellTransferData->szByte);
    }
}

static void NNS_G2dSetCellAnimationSequence(NNSG2dCellAnimation *pCellAnim, const NNSG2dAnimSequence *pAnimSeq) {
    NNS_G2dBindAnimCtrl(&pCellAnim->animCtrl, pAnimSeq);
    ApplyCurrentAnimResult_(pCellAnim);
}

static void NNS_G2dInitAnimCtrl(NNSG2dAnimController *pAnimCtrl) {
    //NNS_G2dInitAnimCallBackFunctor(&pAnimCtrl->callbackFunctor);
    pAnimCtrl->pCurrent = NULL;
    pAnimCtrl->pActiveCurrent = NULL;

    pAnimCtrl->bReverse = FALSE;
    pAnimCtrl->bActive = TRUE;

    pAnimCtrl->currentTime = 0;
    pAnimCtrl->speed = FX32_ONE;

    pAnimCtrl->overriddenPlayMode = NNS_G2D_ANIMATIONPLAYMODE_INVALID;
    pAnimCtrl->pAnimSequence = NULL;
}

void NNS_G2dInitCellAnimation(NNSG2dCellAnimation *pCellAnim, const NNSG2dAnimSequence *pAnimSeq, const NNSG2dCellDataBank *pCellDataBank) {
    pCellAnim->pCellDataBank = pCellDataBank;
    pCellAnim->cellTransferStateHandle = NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE;

    NNSi_G2dSrtcInitControl(&pCellAnim->srtCtrl, NNS_G2D_SRTCONTROLTYPE_SRT);

    NNS_G2dInitAnimCtrl(&pCellAnim->animCtrl);
    NNS_G2dSetCellAnimationSequence(pCellAnim, pAnimSeq);
}

const NNSG2dCellData *NNS_G2dGetCellAnimationCurrentCell(const NNSG2dCellAnimation *pCellAnim) {
    return pCellAnim->pCurrentCell;
}

NNSG2dAnimController *NNS_G2dGetCellAnimationAnimCtrl(NNSG2dCellAnimation *pCellAnim) {
    return &pCellAnim->animCtrl;
}


BOOL NNS_G2dIsAnimCtrlActive(const NNSG2dAnimController *pAnimCtrl) {
    return pAnimCtrl->bActive;
}

void NNS_G2dTickCellAnimation(NNSG2dCellAnimation *pCellAnim, fx32 frames) {
    if (NNS_G2dTickAnimCtrl(&pCellAnim->animCtrl, frames)) {
        ApplyCurrentAnimResult_(pCellAnim);
    }
}


static void NNS_G2dCopyCellAsOamAttr(const NNSG2dCellData *pCell, u16 idx, GXOamAttr *pDst) {
    const NNSG2dCellOAMAttrData *pSrc = pCell->pOamAttrArray + idx;

    pDst->attr0 = pSrc->attr0;
    pDst->attr1 = pSrc->attr1;
    pDst->attr2 = pSrc->attr2;
}

static s16 NNS_G2dRepeatXinCellSpace(s16 srcX) {
    if (srcX > NNS_G2D_CELL_MAX_X) {
        srcX |= 0xFF00;
    }
    return srcX;
}

static s16 NNS_G2dRepeatYinCellSpace(s16 srcY) {
    if (srcY > NNS_G2D_CELL_MAX_Y) {
        srcY |= 0xFF00;
    }
    return srcY;
}

static s16 NNSi_G2dGetOamX(const GXOamAttr *oamAttr) {
    s16 val = (s16) ((GX_OAM_ATTR01_X_MASK & oamAttr->attr01) >> GX_OAM_ATTR01_X_SHIFT);
    return val;
}

static s16 NNSi_G2dGetOamY(const GXOamAttr *oamAttr) {
    s16 val = (s16) ((GX_OAM_ATTR01_Y_MASK & oamAttr->attr01) >> GX_OAM_ATTR01_Y_SHIFT);
    return val;
}


static void NNS_G2dGetOamTransFx32(const GXOamAttr *pOam, NNSG2dFVec2 *pRet) {
    pRet->x = NNS_G2dRepeatXinCellSpace(NNSi_G2dGetOamX(pOam)) * FX32_ONE;
    pRet->y = NNS_G2dRepeatYinCellSpace(NNSi_G2dGetOamY(pOam)) * FX32_ONE;
}


static GXOamShape NNS_G2dGetOAMSize(const GXOamAttr *oamAttr) {
    const GXOamShape result = (GXOamShape) ((GX_OAM_ATTR01_SHAPE_MASK | GX_OAM_ATTR01_SIZE_MASK) & oamAttr->attr01);
    return result;
}

static int NNS_G2dGetOamSizeX(const GXOamShape *oamShape) {
    return NNSi_objSizeWTbl[(*oamShape & GX_OAM_ATTR01_SHAPE_MASK) >> GX_OAM_ATTR01_SHAPE_SHIFT][
        (*oamShape & GX_OAM_ATTR01_SIZE_MASK) >> GX_OAM_ATTR01_SIZE_SHIFT];
}

static int NNS_G2dGetOamSizeY(const GXOamShape *oamShape) {
    return NNSi_objSizeHTbl[(*oamShape & GX_OAM_ATTR01_SHAPE_MASK) >> GX_OAM_ATTR01_SHAPE_SHIFT][
        (*oamShape & GX_OAM_ATTR01_SIZE_MASK) >> GX_OAM_ATTR01_SIZE_SHIFT];
}


static void NNSi_G2dAdjustDifferenceOfRotateOrientation(const GXOamAttr *pOam, const MtxFx22 *pM, NNSG2dFVec2 *pV, BOOL adjustDoubleAffine) {
    const GXOamShape oamShape = NNS_G2dGetOAMSize(pOam);
    const int halfW = NNS_G2dGetOamSizeX(&oamShape) >> 1;
    const int halfH = NNS_G2dGetOamSizeY(&oamShape) >> 1;

    pV->x += -(halfW << FX32_SHIFT) + pM->_00 * halfW + pM->_10 * halfH;
    pV->y += -(halfH << FX32_SHIFT) + pM->_01 * halfW + pM->_11 * halfH;

    if (adjustDoubleAffine) {
        pV->x -= halfW << FX32_SHIFT;
        pV->y -= halfH << FX32_SHIFT;
    }
}

static void MulMtx22(const MtxFx22 *m, const NNSG2dFVec2 *pSrc, NNSG2dFVec2 *pDst) {
    NNSG2dFVec2 temp;
    NNSG2dFVec2 *pV = pDst;
    if (pDst == pSrc) {
        pV = &temp;
    }

    pV->x = (fx32) ((((s64) (m->_00) * pSrc->x + 0x800LL) + ((s64) (m->_10) * pSrc->y + 0x800LL)) >> FX32_SHIFT);
    pV->y = (fx32) ((((s64) (m->_01) * pSrc->x + 0x800LL) + ((s64) (m->_11) * pSrc->y + 0x800LL)) >> FX32_SHIFT);

    if (pV == &temp) {
        *pDst = temp;
    }
}

static void NNSi_G2dRemovePositionAdjustmentFromDoubleAffineOBJ (const GXOamAttr * pOam, NNSG2dFVec2 * pV)
{
    if (G2_GetOBJEffect(pOam) == GX_OAM_EFFECT_AFFINE_DOUBLE) {

        const GXOamShape oamShape = NNS_G2dGetOAMSize(pOam);
        const int halfW = NNS_G2dGetOamSizeX(&oamShape) << (FX32_SHIFT - 1);
        const int halfH = NNS_G2dGetOamSizeY(&oamShape) << (FX32_SHIFT - 1);

        pV->x += halfW;
        pV->y += halfH;
    }
}


u16 NNS_G2dMakeCellToOams(GXOamAttr *pDstOams, u16 numDstOam, const NNSG2dCellData *pCell, const MtxFx22 *pMtxSR, const NNSG2dFVec2 *pBaseTrans,
                          u16 affineIndex, BOOL bDoubleAffine) {
    u16 i = 0;
    NNSG2dFVec2 objTrans;
    GXOamAttr *pDstOam = NULL;
    const u16 numOBJ = (numDstOam < pCell->numOAMAttrs) ? numDstOam : pCell->numOAMAttrs;

    for (i = 0; i < numOBJ; i++) {
        pDstOam = &pDstOams[i];

        NNS_G2dCopyCellAsOamAttr(pCell, i, pDstOam);

        if (pMtxSR != NULL || pBaseTrans != NULL) {
            NNS_G2dGetOamTransFx32(pDstOam, &objTrans);
            if (pMtxSR != NULL) {
                NNSi_G2dRemovePositionAdjustmentFromDoubleAffineOBJ(pDstOam, &objTrans);
                const GXOamEffect effectTypeAfter = (bDoubleAffine) ? GX_OAM_EFFECT_AFFINE_DOUBLE : GX_OAM_EFFECT_AFFINE;
                const BOOL bShouldAdjust = (effectTypeAfter == GX_OAM_EFFECT_AFFINE_DOUBLE);

                MulMtx22(pMtxSR, &objTrans, &objTrans);

                G2_SetOBJEffect(pDstOam, effectTypeAfter, affineIndex);

                NNSi_G2dAdjustDifferenceOfRotateOrientation(pDstOam, pMtxSR, &objTrans, bShouldAdjust);
            }

            if (pBaseTrans != NULL) {
                objTrans.x += pBaseTrans->x;
                objTrans.y += pBaseTrans->y;
            }

            G2_SetOBJPosition(pDstOam, (objTrans.x + 0x800) >> FX32_SHIFT, (objTrans.y + 0x800) >> FX32_SHIFT);
        }
    }
    return numOBJ;
}
