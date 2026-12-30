#pragma once


#include <nitro/types.h>

typedef float fx16;
typedef float fx32;

#define FX32_CONST(x) x


typedef union {
    struct {
        fx32 _00, _01;
        fx32 _10, _11;
    };

    fx32 m[2][2];
    fx32 a[4];
} MtxFx22;

typedef struct {
    fx32 x;
    fx32 y;
    fx32 z;
} VecFx32;

typedef struct NNSG2dSVec2 {
    s16 x;
    s16 y;
} NNSG2dSVec2;

typedef struct NNSG2dFVec2 {
    fx32 x;
    fx32 y;
} NNSG2dFVec2;

typedef union {
    struct {
        fx32 _00, _01;
        fx32 _10, _11;
        fx32 _20, _21;
    };

    fx32 m[3][2];
    fx32 a[6];
} MtxFx32;


void VEC_Set(VecFx32 *a, fx32 x, fx32 y, fx32 z);

float FX_MulFunc(fx32 v1, fx32 v2);

float FX_SinIdx(int idx);

float FX_CosIdx(int idx);

int FX_IAbs(int a);

float FX_Sqrt(fx32 x);

fx32 FX_Inv(fx32 denom);

void CP_SetDiv32_32(u32 numer, u32 denom);

void CP_SetDiv64_32(u64 numer, u32 denom);

void CP_SetDiv64_64(u64 numer, u64 denom);

s64 CP_GetDivResult64();

s32 CP_GetDivResult32();

s64 CP_GetDivRemainder64();

s32 CP_GetDivRemainder32();

void MTX_Rot22(MtxFx22 *pDst, fx32 sinVal, fx32 cosVal);

void MTX_ScaleApply22(const MtxFx22 *pSrc, MtxFx22 *pDst, fx32 x, fx32 y);

void MTX_Identity22(MtxFx22 *pDst);

void VEC_MultAdd(fx32 a, const VecFx32 *v1, const VecFx32 *v2, VecFx32 *pDest);

fx32 VEC_Mag(const VecFx32 *v);

void VEC_Subtract(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab);

void VEC_Normalize(const VecFx32 *pSrc, VecFx32 *pDst);

fx32 VEC_DotProduct(const VecFx32 *a, const VecFx32 *b);

void VEC_Add(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab);
