#pragma once

#include <nitro.h>
#include "nitro/gx/g2_oam.h"
#include <nitro/g2d/fmt/g2d_Vec_data.h>


typedef struct NNSG2dOamManagerInstance {
    u32 dummy;
} NNSG2dOamManagerInstance;

u16 NNS_G2dGetOamManagerOamCapacity(NNSG2dOamManagerInstance *pMan);

u16 NNS_G2dEntryOamManagerAffine(NNSG2dOamManagerInstance *pMan, const MtxFx22 *mtx);

BOOL NNS_G2dEntryOamManagerOam(NNSG2dOamManagerInstance *pMan, const GXOamAttr *pOam, u16 num);

void NNS_G2dResetOamManagerBuffer(NNSG2dOamManagerInstance *pMan);
