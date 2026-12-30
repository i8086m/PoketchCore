#pragma once

#include <nitro/types.h>
#include <nitro/vec_math.h>

typedef enum {
    NNS_G2D_SRTCONTROLTYPE_INVALID,
    NNS_G2D_SRTCONTROLTYPE_SRT,
    NNS_G2D_SRTCONTROLTYPE_MTX2D,
    NNS_G2D_SRTCONTROLTYPE_MTX3D,
    NNS_G2D_SRTCONTROLTYPE_MAX
} NNSG2dSRTControlType;

typedef struct {
    Vec2f scale;
    Vec2 trans;
    uint16_t rotZ;
    uint16_t SRT_EnableFlag;
} NNSG2dSRTData;

typedef struct {
    NNSG2dSRTControlType type;
    NNSG2dSRTData srtData;
} NNSG2dSRTControl;

typedef enum NNSG2dAffineEnable {
    NNS_G2D_AFFINEENABLE_NONE = 0x00,
    NNS_G2D_AFFINEENABLE_SCALE = 0x02,
    NNS_G2D_AFFINEENABLE_ROTATE = 0x04,
    NNS_G2D_AFFINEENABLE_TRANS = 0x08,
    NNS_G2D_AFFINEENABLE_MAX = 0x10
} NNSG2dAffineEnable;
