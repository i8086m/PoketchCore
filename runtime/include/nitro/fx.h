#pragma once


#include <nitro/types.h>

typedef union {
    struct {
        float _00, _01;
        float _10, _11;
    };

    float m[2][2];
    float a[4];
} MtxFx22;

typedef struct {
    float x;
    float y;
    float z;
} VecFx32;

typedef struct NNSG2dSVec2 {
    s16 x;
    s16 y;
} NNSG2dSVec2;

typedef struct NNSG2dFVec2 {
    float x;
    float y;
} NNSG2dFVec2;

typedef union {
    struct {
        float _00, _01;
        float _10, _11;
        float _20, _21;
    };

    float m[3][2];
    float a[6];
} MtxFx32;


void VEC_Set(VecFx32 *a, float x, float y, float z);

float FX_MulFunc(float v1, float v2);

float FX_SinIdx(int idx);

float FX_CosIdx(int idx);

int FX_IAbs(int a);

float FX_Sqrt(float x);

float FX_Inv(float denom);

void CP_SetDiv32_32(u32 numer, u32 denom);

void CP_SetDiv64_32(u64 numer, u32 denom);

void CP_SetDiv64_64(u64 numer, u64 denom);

s64 CP_GetDivResult64();

s32 CP_GetDivResult32();

s64 CP_GetDivRemainder64();

s32 CP_GetDivRemainder32();

void MTX_Rot22(MtxFx22 *pDst, float sinVal, float cosVal);

void MTX_ScaleApply22(const MtxFx22 *pSrc, MtxFx22 *pDst, float x, float y);

void MTX_Identity22(MtxFx22 *pDst);

void VEC_MultAdd(float a, const VecFx32 *v1, const VecFx32 *v2, VecFx32 *pDest);

float VEC_Mag(const VecFx32 *v);

void VEC_Subtract(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab);

void VEC_Normalize(const VecFx32 *pSrc, VecFx32 *pDst);

float VEC_DotProduct(const VecFx32 *a, const VecFx32 *b);

void VEC_Add(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab);
