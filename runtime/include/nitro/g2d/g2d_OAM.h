#pragma once

#include <nitro.h>
#include "nitro/gx/g2_oam.h"

typedef enum NNSG2dOamType {
    NNS_G2D_OAMTYPE_MAIN = 0,
    NNS_G2D_OAMTYPE_SUB,
    NNS_G2D_OAMTYPE_SOFTWAREEMULATION,
    NNS_G2D_OAMTYPE_INVALID,
    NNS_G2D_OAMTYPE_MAX
} NNSG2dOamType;

typedef struct NNSG2dOAMManageArea {
    u16 fromIdx;
    u16 toIdx;
    u16 currentIdx;
} NNSG2dOAMManageArea;

typedef struct NNSG2dOamManagerInstance {
    NNSG2dOamType type;
    NNSG2dOAMManageArea managedAttrArea;
    NNSG2dOAMManageArea managedAffineArea;
    u16 GUID;
    u16 pad16_;
    BOOL bFastTransferEnable;
    float spriteZoffsetStep;
} NNSG2dOamManagerInstance;

u16 NNS_G2dGetOamManagerOamCapacity(NNSG2dOamManagerInstance *pMan);

u16 NNS_G2dEntryOamManagerAffine(NNSG2dOamManagerInstance *pMan, const MtxFx22 *mtx);

BOOL NNS_G2dEntryOamManagerOam(NNSG2dOamManagerInstance *pMan, const GXOamAttr *pOam, u16 num);

void NNS_G2dResetOamManagerBuffer(NNSG2dOamManagerInstance *pMan);

BOOL NNS_G2dGetNewOamManagerInstance(NNSG2dOamManagerInstance * pMan, u16 fromOBJ, u16 numOBJ, u16 fromAffine, u16 numAffine, NNSG2dOamType type);

void NNS_G2dApplyAndResetOamManagerBuffer(NNSG2dOamManagerInstance *pMan);

void NNS_G2dInitOamManagerModule();
