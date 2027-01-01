#pragma once

#include "nitro/oam.h"

uint16_t NNS_G2dGetOamManagerOamCapacity();

uint16_t NNS_G2dEntryOamManagerAffine(const Mtx22 *mtx);

bool NNS_G2dEntryOamManagerOam(const GXOamAttr *pOam, uint16_t num);

void NNS_G2dResetOamManagerBuffer();

void NNS_G2dApplyAndResetOamManagerBuffer();
