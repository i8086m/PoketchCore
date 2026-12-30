#pragma once

#define GX_OAM_ATTR01_RSENABLE_SHIFT                      8
#define GX_OAM_ATTR01_HF_SHIFT                            28
#define GX_OAM_ATTR01_VF_SHIFT                            29
#define GX_OAM_ATTR01_FLIP_MASK                           0x30000000
#define GX_OAM_ATTR01_RSENABLE_MASK                       0x00000300
#define GX_OAM_ATTR01_RS_MASK                             0x3e000000
#define GX_OAM_ATTR01_RS_SHIFT                            25
#define GX_OAM_ATTR01_SIZE_MASK                           0xc0000000

#define GX_OAM_ATTR01_X_SHIFT                             16
#define GX_OAM_ATTR01_X_SIZE                              9
#define GX_OAM_ATTR01_X_MASK                              0x01ff0000

#define GX_OAM_ATTR01_Y_SHIFT                             0
#define GX_OAM_ATTR01_Y_SIZE                              8
#define GX_OAM_ATTR01_Y_MASK                              0x000000ff

#include "vec_math.h"


typedef enum {
    GX_OAM_MODE_NORMAL = 0,
    GX_OAM_MODE_XLU = 1,
    GX_OAM_MODE_OBJWND = 2,
    GX_OAM_MODE_BITMAPOBJ = 3
} GXOamMode;

typedef struct {
    union {
        u32 attr01;

        struct {
            u16 attr0;
            u16 attr1;
        };

        struct {
            u32 y: 8;
            u32 rsMode: 2;
            u32 objMode: 2;
            u32 mosaic: 1;
            u32 colorMode: 1;
            u32 shape: 2;

            u32 x: 9;
            u32 rsParam: 5;
            u32 size: 2;
        };

        struct {
            u32 _0: 28;
            u32 flipH: 1;
            u32 flipV: 1;
            u32 _1: 2;
        };
    };

    union {
        struct {
            u16 attr2;
            u16 _3;
        };

        u32 attr23;

        struct {
            u32 charNo: 10;
            u32 priority: 2;
            u32 cParam: 4;
            u32 _2: 16;
        };
    };
} GXOamAttr;

typedef struct {
    u16 _0;
    u16 _1;
    u16 _2;
    s16 PA;
    u16 _4;
    u16 _5;
    u16 _6;
    s16 PB;
    u16 _8;
    u16 _9;
    u16 _10;
    s16 PC;
    u16 _12;
    u16 _13;
    u16 _14;
    s16 PD;
} GXOamAffine;


typedef enum {
    GX_OAM_EFFECT_NONE = (0 << GX_OAM_ATTR01_RSENABLE_SHIFT) | (0 << GX_OAM_ATTR01_HF_SHIFT) | (0 << GX_OAM_ATTR01_VF_SHIFT),
    GX_OAM_EFFECT_FLIP_H = (0 << GX_OAM_ATTR01_RSENABLE_SHIFT) | (1 << GX_OAM_ATTR01_HF_SHIFT) | (0 << GX_OAM_ATTR01_VF_SHIFT),
    GX_OAM_EFFECT_FLIP_V = (0 << GX_OAM_ATTR01_RSENABLE_SHIFT) | (0 << GX_OAM_ATTR01_HF_SHIFT) | (1 << GX_OAM_ATTR01_VF_SHIFT),
    GX_OAM_EFFECT_FLIP_HV = (0 << GX_OAM_ATTR01_RSENABLE_SHIFT) | (1 << GX_OAM_ATTR01_HF_SHIFT) | (1 << GX_OAM_ATTR01_VF_SHIFT),
    GX_OAM_EFFECT_AFFINE = (1 << GX_OAM_ATTR01_RSENABLE_SHIFT),
    GX_OAM_EFFECT_NODISPLAY = (2 << GX_OAM_ATTR01_RSENABLE_SHIFT),
    GX_OAM_EFFECT_AFFINE_DOUBLE = (3 << GX_OAM_ATTR01_RSENABLE_SHIFT)
} GXOamEffect;


void G2_SetOBJEffect(GXOamAttr *oam, GXOamEffect effect, int rsParam);

void G2_SetOBJPosition(GXOamAttr *oam, int x, int y);

void G2_SetOBJAffine(GXOamAffine *oam, const Mtx22 *mtx);

GXOamEffect G2_GetOBJEffect(const GXOamAttr *oam);
