#pragma once


#include <nitro/types.h>


typedef struct {
    float _00, _01;
    float _10, _11;
} Mtx22;

typedef struct Vec2 {
    s16 x;
    s16 y;
} Vec2;

typedef struct Vec2f {
    float x;
    float y;
} Vec2f;

typedef struct {
    float x;
    float y;
    float z;
} Vec3f;


float SinIdx(int idx);

float CosIdx(int idx);

void MTX_Rot22(Mtx22 *pDst, float sinVal, float cosVal);

void MTX_ScaleApply22(const Mtx22 *pSrc, Mtx22 *pDst, float x, float y);

void MTX_Identity22(Mtx22 *pDst);

void VEC_Set(Vec3f *a, float x, float y, float z);

void VEC_Add(const Vec3f *a, const Vec3f *b, Vec3f *ab);

void VEC_Subtract(const Vec3f *a, const Vec3f *b, Vec3f *ab);

void VEC_MultAdd(float a, const Vec3f *v1, const Vec3f *v2, Vec3f *pDest);

float VEC_DotProduct(const Vec3f *a, const Vec3f *b);

float VEC_Mag(const Vec3f *v);

void VEC_Normalize(const Vec3f *pSrc, Vec3f *pDst);

void CP_SetDiv32_32(u32 numer, u32 denom);

void CP_SetDiv64_32(u64 numer, u32 denom);

void CP_SetDiv64_64(u64 numer, u64 denom);

s64 CP_GetDivResult64();

s32 CP_GetDivResult32();

s64 CP_GetDivRemainder64();

s32 CP_GetDivRemainder32();
