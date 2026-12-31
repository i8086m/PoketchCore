#include <math.h>
#include <stdio.h>
#include <nitro/g2d/g2d_CellAnimation.h>

#include "nitro/memory.h"


const uint16_t NNSi_objSizeWTbl[3][4] = {{8, 16, 32, 64}, {16, 32, 32, 64}, {8, 8, 16, 32}};


const uint16_t NNSi_objSizeHTbl[3][4] = {{8, 16, 32, 64,}, {8, 8, 16, 32,}, {16, 32, 32, 64}};


#define GX_OAM_ATTR01_SHAPE_SHIFT                         14
#define GX_OAM_ATTR01_SIZE_SHIFT                          30
#define GX_OAM_ATTR01_SHAPE_MASK                          0x0000c000

#ifndef NNS_G2D_LIMIT_CELL_X_128
#define NNS_G2D_CELL_MAX_X                  255
#else
#define NNS_G2D_CELL_MAX_X                  127
#endif
#define NNS_G2D_CELL_MAX_Y                  127


#define NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE    (uint32_t)0xFFFFFFFF
#define NNS_G2D_CELLBK_ATTR_CELLWITHBR      0x1

#define NNS_G2D_ANIMELEM_MASK                 0x00FF

typedef struct NNSG2dAnimDataSRT {
    uint16_t index;
    uint16_t rotZ;
    int32_t sx; // FX32 (fixed-point) in assets
    int32_t sy; // FX32 (fixed-point) in assets
    int16_t px;
    int16_t py;
} NNSG2dAnimDataSRT;

typedef enum NNS_G2D_VRAM_TYPE {
    NNS_G2D_VRAM_TYPE_3DMAIN = 0,
    NNS_G2D_VRAM_TYPE_2DMAIN = 1,
    NNS_G2D_VRAM_TYPE_2DSUB = 2,
    NNS_G2D_VRAM_TYPE_2DBOTH = 3,
    NNS_G2D_VRAM_TYPE_MAX = 3
} NNS_G2D_VRAM_TYPE;


typedef struct NNSG2dVRamLocation {
    uint32_t baseAddrOfVram[NNS_G2D_VRAM_TYPE_MAX];
} NNSG2dVRamLocation;


typedef struct NNSG2dCellTransferState {
    NNSG2dVRamLocation dstVramLocation;
    uint32_t szDst;
    const void *pSrcNCGR;
    const void *pSrcNCBR;
    uint32_t szSrcData;
    bool bActive;
    uint32_t bDrawn;
    uint32_t bTransferRequested;
    uint32_t srcOffset;
    uint32_t szByte;
} NNSG2dCellTransferState;

typedef enum NNSG2dAnimationElement {
    NNS_G2D_ANIMELEMENT_INDEX = 0x0,
    NNS_G2D_ANIMELEMENT_INDEX_SRT,
    NNS_G2D_ANIMELEMENT_INDEX_T,
    NNS_G2D_ANIMELEMENT_MAX
} NNSG2dAnimationElement;

typedef struct NNSG2dAnimDataT {
    uint16_t index;
    uint16_t pad_;
    int16_t px;
    int16_t py;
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

static NNSG2dCellTransferState *s_pCellStateArray = nullptr;


static bool NNS_G2dTickAnimCtrl(NNSG2dAnimController *pAnimCtrl, float frames);


static void NNSi_G2dSrtcSetInitialValue(NNSG2dSRTControl *pCtrl) {
    MI_CpuFill16(&pCtrl->srtData, 0, sizeof(NNSG2dSRTData));

    pCtrl->srtData.scale.x = 1.0f;
    pCtrl->srtData.scale.y = 1.0f;
}

static void NNSi_G2dSrtcInitControl(NNSG2dSRTControl *pCtrl, NNSG2dSRTControlType type) {
    pCtrl->type = type;

    NNSi_G2dSrtcSetInitialValue(pCtrl);
}

static const NNSG2dAnimFrame *GetFrameLoopBegin_(const NNSG2dAnimSequence *pSequence) {
    return pSequence->pAnmFrameArray + pSequence->loopStartFrameIdx;
}


static bool IsAnimCtrlMovingForward_(const NNSG2dAnimController *pAnimCtrl) {
    return (pAnimCtrl->speed > 0) ^ (pAnimCtrl->bReverse) ? true : false;
}

static const NNSG2dAnimFrame *GetFrameEnd_(const NNSG2dAnimSequence *pSequence) {
    return pSequence->pAnmFrameArray + (pSequence->numFrames);
}

static bool ShouldAnmCtrlMoveNext_(NNSG2dAnimController *pAnimCtrl) {
    if (pAnimCtrl->bActive && (pAnimCtrl->currentTime >= 1.0f * (int) pAnimCtrl->pCurrent->frames)) {
        return true;
    }

    return false;
}


static void MoveNext_(NNSG2dAnimController *pAnimCtrl) {
    if (IsAnimCtrlMovingForward_(pAnimCtrl)) {
        pAnimCtrl->pCurrent++;
    } else {
        pAnimCtrl->pCurrent--;
    }
}

static bool IsReachStartEdge_(const NNSG2dAnimController *pAnimCtrl, const NNSG2dAnimFrame *pFrame) {
    return (pFrame <= (GetFrameLoopBegin_(pAnimCtrl->pAnimSequence) - 1)) ? true : false;
}


static NNSG2dAnimationPlayMode GetAnimationPlayMode_(const NNSG2dAnimController *pAnimCtrl) {
    if (pAnimCtrl->overriddenPlayMode != NNS_G2D_ANIMATIONPLAYMODE_INVALID) {
        return pAnimCtrl->overriddenPlayMode;
    }
    return pAnimCtrl->pAnimSequence->playMode;
}


static bool IsReachEdge_(const NNSG2dAnimController *pAnimCtrl, const NNSG2dAnimFrame *pFrame) {
    if (IsAnimCtrlMovingForward_(pAnimCtrl)) {
        return (pFrame >= GetFrameEnd_(pAnimCtrl->pAnimSequence)) ? true : false;
    }
    return IsReachStartEdge_(pAnimCtrl, pFrame);
}

static bool IsReversePlayAnim_(const NNSG2dAnimController *pAnimCtrl) {
    {
        const NNSG2dAnimationPlayMode playMode = GetAnimationPlayMode_(pAnimCtrl);

        return (playMode == NNS_G2D_ANIMATIONPLAYMODE_REVERSE || playMode == NNS_G2D_ANIMATIONPLAYMODE_REVERSE_LOOP) ? true : false;
    }
}

static bool IsLoopAnimSequence_(const NNSG2dAnimController *pAnimCtrl) {
    {
        const NNSG2dAnimationPlayMode playMode = GetAnimationPlayMode_(pAnimCtrl);

        return (playMode == NNS_G2D_ANIMATIONPLAYMODE_FORWARD_LOOP || playMode == NNS_G2D_ANIMATIONPLAYMODE_REVERSE_LOOP) ? true : false;
    }
}

static void NNS_G2dStopAnimCtrl(NNSG2dAnimController *pAnimCtrl) {
    pAnimCtrl->bActive = false;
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
    pAnimCtrl->bReverse = pAnimCtrl->bReverse ^ true;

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


static bool NNS_G2dTickAnimCtrl(NNSG2dAnimController *pAnimCtrl, float frames) {
    bool bChangeFrame = false;

    if (pAnimCtrl->bActive != true) {
        return false;
    }

    pAnimCtrl->currentTime += fabsf(pAnimCtrl->speed * frames);

    while (ShouldAnmCtrlMoveNext_(pAnimCtrl)) {
        bChangeFrame = true;

        pAnimCtrl->currentTime -= 1.0f * (float) pAnimCtrl->pCurrent->frames;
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

static NNSG2dCellTransferState *GetValidCellTransferState_(uint32_t validHandle) {
    return &s_pCellStateArray[validHandle];
}

NNSG2dCellTransferState *NNSi_G2dGetCellTransferState(uint32_t handle) {
    return GetValidCellTransferState_(handle);
}


static void NNS_G2dSetCellTransferStateRequested(uint32_t handle, uint32_t srcOffset, uint32_t szByte) {
    NNSG2dCellTransferState *pState = NNSi_G2dGetCellTransferState(handle);


    pState->bTransferRequested = 0xFFFFFFFF;
    pState->srcOffset = srcOffset;
    pState->szByte = szByte;
}

bool NNSi_G2dCellBankHasBR(const NNSG2dCellDataBank *pCellBank) {
    return pCellBank->cellBankAttr & NNS_G2D_CELLBK_ATTR_CELLWITHBR;
}


const NNSG2dCellData *NNS_G2dGetCellDataByIdx(const NNSG2dCellDataBank *pCellData, uint16_t idx) {
    if (idx >= pCellData->numCells) {
        return nullptr;
    }

    if (NNSi_G2dCellBankHasBR(pCellData)) {
        const NNSG2dCellDataWithBR *pCellBR = (const NNSG2dCellDataWithBR *) (pCellData->pCellDataArrayHead) + idx;
        return &pCellBR->cellData;
    } else {
        return pCellData->pCellDataArrayHead + idx;
    }
}

static bool NNS_G2dCellDataBankHasVramTransferData(const NNSG2dCellDataBank *pCellBank) {
    return pCellBank->pVramTransferData != nullptr;
}

static void *NNS_G2dGetAnimCtrlCurrentElement(NNSG2dAnimController *pAnimCtrl) {
    return pAnimCtrl->pActiveCurrent->pContent;
}


static NNSG2dAnimationElement NNSi_G2dGetAnimSequenceElementType(uint32_t animType) {
    return (NNSG2dAnimationElement) (animType & NNS_G2D_ANIMELEM_MASK);
}


static void NNSi_G2dSrtcAffineFlagON(NNSG2dSRTControl *pSRT, uint16_t newFlag) {
    pSRT->srtData.SRT_EnableFlag |= (uint16_t) newFlag;
}


static void NNSi_G2dSrtcSetTrans(NNSG2dSRTControl *pCtrl, int16_t x, int16_t y) {
    if (pCtrl->type == NNS_G2D_SRTCONTROLTYPE_SRT) {
        NNSi_G2dSrtcAffineFlagON(pCtrl, NNS_G2D_AFFINEENABLE_TRANS);
        pCtrl->srtData.trans.x = x;
        pCtrl->srtData.trans.y = y;
    }
}

static void NNSi_G2dSrtcSetSRTRotZ(NNSG2dSRTControl *pCtrl, uint16_t rotZ) {
    if (pCtrl->type == NNS_G2D_SRTCONTROLTYPE_SRT) {
        NNSi_G2dSrtcAffineFlagON(pCtrl, NNS_G2D_AFFINEENABLE_ROTATE);
        pCtrl->srtData.rotZ = rotZ;
    }
}

static void NNSi_G2dSrtcSetSRTScale(NNSG2dSRTControl *pCtrl, float x, float y) {
    if (pCtrl->type == NNS_G2D_SRTCONTROLTYPE_SRT) {
        NNSi_G2dSrtcAffineFlagON(pCtrl, NNS_G2D_AFFINEENABLE_SCALE);

        pCtrl->srtData.scale.x = x;
        pCtrl->srtData.scale.y = y;
    }
}

static bool NNSi_G2dIsCellAnimVramTransferHandleValid(const NNSG2dCellAnimation *pCellAnim) {
    return pCellAnim->cellTransferStateHandle != NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE;
}

static const NNSG2dCellVramTransferData *NNSi_G2dGetCellVramTransferData(const NNSG2dCellDataBank *pCellBank, uint16_t cellIdx) {
    const NNSG2dVramTransferData *pTransferData = pCellBank->pVramTransferData;
    return &pTransferData->pCellTransferDataArray[cellIdx];
}

static void ApplyCurrentAnimResult_(NNSG2dCellAnimation *pCellAnim) {
    const NNSG2dAnimDataSRT *pAnimResult = nullptr;
    const NNSG2dCellDataBank *pCellBank = nullptr;


    if (pCellAnim->animCtrl.pActiveCurrent->frames == 0) {
        return;
    }
    pAnimResult = (const NNSG2dAnimDataSRT *) NNS_G2dGetAnimCtrlCurrentElement(&pCellAnim->animCtrl);

    pCellBank = pCellAnim->pCellDataBank;

    pCellAnim->pCurrentCell = NNS_G2dGetCellDataByIdx(pCellBank, pAnimResult->index);


    const NNSG2dAnimationElement elemType = NNSi_G2dGetAnimSequenceElementType(pCellAnim->animCtrl.pAnimSequence->animType);
    NNSi_G2dSrtcInitControl(&pCellAnim->srtCtrl, NNS_G2D_SRTCONTROLTYPE_SRT);

    if (elemType != NNS_G2D_ANIMELEMENT_INDEX) {
        if (elemType == NNS_G2D_ANIMELEMENT_INDEX_T) {
            const NNSG2dAnimDataT *pAnmResT = (const NNSG2dAnimDataT *) pAnimResult;
            NNSi_G2dSrtcSetTrans(&pCellAnim->srtCtrl, pAnmResT->px, pAnmResT->py);
        } else {
            NNSi_G2dSrtcSetSRTScale(&pCellAnim->srtCtrl, pAnimResult->sx / 4096.0f, pAnimResult->sy / 4096.0f);
            NNSi_G2dSrtcSetSRTRotZ(&pCellAnim->srtCtrl, pAnimResult->rotZ);
            NNSi_G2dSrtcSetTrans(&pCellAnim->srtCtrl, pAnimResult->px, pAnimResult->py);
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
    pAnimCtrl->pCurrent = nullptr;
    pAnimCtrl->pActiveCurrent = nullptr;

    pAnimCtrl->bReverse = false;
    pAnimCtrl->bActive = true;

    pAnimCtrl->currentTime = 0;
    pAnimCtrl->speed = 1.0f;

    pAnimCtrl->overriddenPlayMode = NNS_G2D_ANIMATIONPLAYMODE_INVALID;
    pAnimCtrl->pAnimSequence = nullptr;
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


bool NNS_G2dIsAnimCtrlActive(const NNSG2dAnimController *pAnimCtrl) {
    return pAnimCtrl->bActive;
}

void NNS_G2dTickCellAnimation(NNSG2dCellAnimation *pCellAnim, float frames) {
    if (NNS_G2dTickAnimCtrl(&pCellAnim->animCtrl, frames)) {
        ApplyCurrentAnimResult_(pCellAnim);
    }
}


static void NNS_G2dCopyCellAsOamAttr(const NNSG2dCellData *pCell, uint16_t idx, GXOamAttr *pDst) {
    const NNSG2dCellOAMAttrData *pSrc = pCell->pOamAttrArray + idx;

    pDst->attr0 = pSrc->attr0;
    pDst->attr1 = pSrc->attr1;
    pDst->attr2 = pSrc->attr2;
}

static int16_t NNS_G2dRepeatXinCellSpace(int16_t srcX) {
    if (srcX > NNS_G2D_CELL_MAX_X) {
        srcX |= (int16_t) 0xFF00;
    }
    return srcX;
}

static int16_t NNS_G2dRepeatYinCellSpace(int16_t srcY) {
    if (srcY > NNS_G2D_CELL_MAX_Y) {
        srcY |= (int16_t) 0xFF00;
    }
    return srcY;
}

static int16_t NNSi_G2dGetOamX(const GXOamAttr *oamAttr) {
    int16_t val = (int16_t) ((GX_OAM_ATTR01_X_MASK & oamAttr->attr01) >> GX_OAM_ATTR01_X_SHIFT);
    return val;
}

static int16_t NNSi_G2dGetOamY(const GXOamAttr *oamAttr) {
    int16_t val = (int16_t) ((GX_OAM_ATTR01_Y_MASK & oamAttr->attr01) >> GX_OAM_ATTR01_Y_SHIFT);
    return val;
}


static void NNS_G2dGetOamTransFx32(const GXOamAttr *pOam, Vec2f *pRet) {
    pRet->x = NNS_G2dRepeatXinCellSpace(NNSi_G2dGetOamX(pOam));
    pRet->y = NNS_G2dRepeatYinCellSpace(NNSi_G2dGetOamY(pOam));
}


static GXOamShape NNS_G2dGetOAMSize(const GXOamAttr *oamAttr) {
    const GXOamShape result = (GXOamShape) ((GX_OAM_ATTR01_SHAPE_MASK | GX_OAM_ATTR01_SIZE_MASK) & oamAttr->attr01);
    return result;
}

static float NNS_G2dGetOamSizeX(const GXOamShape *oamShape) {
    return NNSi_objSizeWTbl[(*oamShape & GX_OAM_ATTR01_SHAPE_MASK) >> GX_OAM_ATTR01_SHAPE_SHIFT][
        (*oamShape & GX_OAM_ATTR01_SIZE_MASK) >> GX_OAM_ATTR01_SIZE_SHIFT];
}

static float NNS_G2dGetOamSizeY(const GXOamShape *oamShape) {
    return NNSi_objSizeHTbl[(*oamShape & GX_OAM_ATTR01_SHAPE_MASK) >> GX_OAM_ATTR01_SHAPE_SHIFT][
        (*oamShape & GX_OAM_ATTR01_SIZE_MASK) >> GX_OAM_ATTR01_SIZE_SHIFT];
}


static void NNSi_G2dAdjustDifferenceOfRotateOrientation(const GXOamAttr *pOam, const Mtx22 *pM, Vec2f *pV, bool adjustDoubleAffine) {
    const GXOamShape oamShape = NNS_G2dGetOAMSize(pOam);
    const float halfW = NNS_G2dGetOamSizeX(&oamShape) * 0.5f;
    const float halfH = NNS_G2dGetOamSizeY(&oamShape) * 0.5f;

    pV->x += -halfW + pM->_00 * halfW + pM->_10 * halfH;
    pV->y += -halfH + pM->_01 * halfW + pM->_11 * halfH;

    if (adjustDoubleAffine) {
        pV->x -= halfW;
        pV->y -= halfH;
    }
}

static void MulMtx22(
    const Mtx22 *m,
    const Vec2f *pSrc,
    Vec2f *pDst) {
    Vec2f temp;
    Vec2f *pV = pDst;

    if (pDst == pSrc) {
        pV = &temp;
    }

    pV->x = m->_00 * pSrc->x + m->_10 * pSrc->y;
    pV->y = m->_01 * pSrc->x + m->_11 * pSrc->y;

    if (pV == &temp) {
        *pDst = temp;
    }
}

static void NNSi_G2dRemovePositionAdjustmentFromDoubleAffineOBJ(const GXOamAttr *pOam, Vec2f *pV) {
    if (G2_GetOBJEffect(pOam) == GX_OAM_EFFECT_AFFINE_DOUBLE) {
        const GXOamShape oamShape = NNS_G2dGetOAMSize(pOam);
        const float halfW = NNS_G2dGetOamSizeX(&oamShape) * 0.5f;
        const float halfH = NNS_G2dGetOamSizeY(&oamShape) * 0.5f;

        pV->x += halfW;
        pV->y += halfH;
    }
}


uint16_t NNS_G2dMakeCellToOams(GXOamAttr *pDstOams, uint16_t numDstOam, const NNSG2dCellData *pCell, const Mtx22 *pMtxSR, const Vec2f *pBaseTrans,
                          uint16_t affineIndex, bool bDoubleAffine) {
    uint16_t i = 0;
    Vec2f objTrans;
    GXOamAttr *pDstOam = nullptr;
    const uint16_t numOBJ = (numDstOam < pCell->numOAMAttrs) ? numDstOam : pCell->numOAMAttrs;

    for (i = 0; i < numOBJ; i++) {
        pDstOam = &pDstOams[i];

        NNS_G2dCopyCellAsOamAttr(pCell, i, pDstOam);

        if (pMtxSR != nullptr || pBaseTrans != nullptr) {
            NNS_G2dGetOamTransFx32(pDstOam, &objTrans);
            if (pMtxSR != nullptr) {
                NNSi_G2dRemovePositionAdjustmentFromDoubleAffineOBJ(pDstOam, &objTrans);
                const GXOamEffect effectTypeAfter = (bDoubleAffine) ? GX_OAM_EFFECT_AFFINE_DOUBLE : GX_OAM_EFFECT_AFFINE;
                const bool bShouldAdjust = (effectTypeAfter == GX_OAM_EFFECT_AFFINE_DOUBLE);

                MulMtx22(pMtxSR, &objTrans, &objTrans);

                G2_SetOBJEffect(pDstOam, effectTypeAfter, affineIndex);

                NNSi_G2dAdjustDifferenceOfRotateOrientation(pDstOam, pMtxSR, &objTrans, bShouldAdjust);
            }

            if (pBaseTrans != nullptr) {
                objTrans.x += pBaseTrans->x;
                objTrans.y += pBaseTrans->y;
            }

            G2_SetOBJPosition(pDstOam, (int) objTrans.x, (int) objTrans.y);
        }
    }
    return numOBJ;
}
