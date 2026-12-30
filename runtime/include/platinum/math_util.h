#pragma once

#include <nitro/fx.h>


enum AffineTransformationMatrixMode {
    AFFINE_MODE_NORMAL = 0,
    AFFINE_MODE_MAX_256,
    AFFINE_MODE_MAX_360,
};

typedef struct Vec2F32 {
    f32 x;
    f32 y;
} Vec2F32;

typedef struct Point2D {
    s16 x;
    s16 y;
} Point2D;

typedef struct Vec2s32 {
    s32 x;
    s32 y;
} Vec2s32;

float CalcSineDegrees(u16 degrees);

float CalcCosineDegrees(u16 degrees);

float CalcSineDegrees_Wraparound(u16 degrees);

float CalcCosineDegrees_Wraparound(u16 degrees);

u16 CalcAngleRotationIdx(u16 degrees);

float CalcSineDegrees_FX32(float degrees);

float CalcCosineDegrees_FX32(float degrees);

void MTRNG_SetSeed(u32 seed);

u32 MTRNG_Next();

void CreateAffineTransformationMatrix(MtxFx22 *matrix, u16 degrees, float xScale, float yScale, u8 mode);
