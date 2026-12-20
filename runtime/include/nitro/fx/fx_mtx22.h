#pragma once

#include <nitro/fx/fx.h>
#include <nitro/mi/memory.h>


void MTX_Rot22(MtxFx22 *pDst, fx32 sinVal, fx32 cosVal);

void MTX_ScaleApply22(const MtxFx22 *pSrc, MtxFx22 *pDst, fx32 x, fx32 y);

void MTX_Identity22(MtxFx22 *pDst);
