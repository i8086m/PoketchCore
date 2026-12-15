#pragma once

#include <nitro.h>
#include <nnsys/g2d/g2d_config.h>

#define NNS_G2D_NUM_COLOR_PALETTE   16


typedef struct NNSG2dPaletteSwapTable {
    u16 paletteIndex[NNS_G2D_NUM_COLOR_PALETTE];
} NNSG2dPaletteSwapTable;
