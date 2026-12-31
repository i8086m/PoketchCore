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

#include "nitro/vec_math.h"


typedef enum {
    GX_OAM_MODE_NORMAL = 0,
    GX_OAM_MODE_XLU = 1,
    GX_OAM_MODE_OBJWND = 2,
    GX_OAM_MODE_BITMAPOBJ = 3
} GXOamMode;

typedef struct {
    union {
        uint32_t attr01;

        struct {
            uint16_t attr0;
            uint16_t attr1;
        };

        struct {
            uint32_t y: 8;
            uint32_t rsMode: 2;
            uint32_t objMode: 2;
            uint32_t mosaic: 1;
            uint32_t colorMode: 1;
            uint32_t shape: 2;

            uint32_t x: 9;
            uint32_t rsParam: 5;
            uint32_t size: 2;
        };

        struct {
            uint32_t _0: 28;
            uint32_t flipH: 1;
            uint32_t flipV: 1;
            uint32_t _1: 2;
        };
    };

    union {
        struct {
            uint16_t attr2;
            uint16_t _3;
        };

        uint32_t attr23;

        struct {
            uint32_t charNo: 10;
            uint32_t priority: 2;
            uint32_t cParam: 4;
            uint32_t _2: 16;
        };
    };
} GXOamAttr;

typedef struct {
    uint16_t _0;
    uint16_t _1;
    uint16_t _2;
    int16_t PA;
    uint16_t _4;
    uint16_t _5;
    uint16_t _6;
    int16_t PB;
    uint16_t _8;
    uint16_t _9;
    uint16_t _10;
    int16_t PC;
    uint16_t _12;
    uint16_t _13;
    uint16_t _14;
    int16_t PD;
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
