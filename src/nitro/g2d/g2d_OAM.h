#pragma once

#include "nitro/nitro.h"
#include "nitro/gx/g2_oam.h"

typedef enum NNSG2dOamType {
    NNS_G2D_OAMTYPE_MAIN = 0,
    NNS_G2D_OAMTYPE_SUB,
    NNS_G2D_OAMTYPE_SOFTWAREEMULATION,
    NNS_G2D_OAMTYPE_INVALID,
    NNS_G2D_OAMTYPE_MAX
} NNSG2dOamType;

typedef struct NNSG2dOAMManageArea {
    uint16_t fromIdx;
    uint16_t toIdx;
    uint16_t currentIdx;
} NNSG2dOAMManageArea;

typedef struct NNSG2dOamManagerInstance {
    NNSG2dOamType type;
    NNSG2dOAMManageArea managedAttrArea;
    NNSG2dOAMManageArea managedAffineArea;
    uint16_t GUID;
    uint16_t pad16_;
    bool bFastTransferEnable;
    float spriteZoffsetStep;
} NNSG2dOamManagerInstance;

uint16_t NNS_G2dGetOamManagerOamCapacity(NNSG2dOamManagerInstance *pMan);

uint16_t NNS_G2dEntryOamManagerAffine(NNSG2dOamManagerInstance *pMan, const Mtx22 *mtx);

bool NNS_G2dEntryOamManagerOam(NNSG2dOamManagerInstance *pMan, const GXOamAttr *pOam, uint16_t num);

void NNS_G2dResetOamManagerBuffer(NNSG2dOamManagerInstance *pMan);

bool NNS_G2dGetNewOamManagerInstance(NNSG2dOamManagerInstance * pMan, uint16_t fromOBJ, uint16_t numOBJ, uint16_t fromAffine, uint16_t numAffine, NNSG2dOamType type);

void NNS_G2dApplyAndResetOamManagerBuffer(NNSG2dOamManagerInstance *pMan);

void NNS_G2dInitOamManagerModule();
