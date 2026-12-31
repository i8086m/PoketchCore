#pragma once

#include <nitro/vec_math.h>


enum AffineTransformationMatrixMode {
    AFFINE_MODE_NORMAL = 0,
    AFFINE_MODE_MAX_256,
    AFFINE_MODE_MAX_360,
};

typedef struct Vec2F32 {
    float x;
    float y;
} Vec2F32;

typedef struct Point2D {
    int16_t x;
    int16_t y;
} Point2D;

typedef struct Vec2int32_t {
    int32_t x;
    int32_t y;
} Vec2int32_t;

float CalcSineDegrees(uint16_t degrees);

float CalcCosineDegrees(uint16_t degrees);

float CalcSineDegrees_Wraparound(uint16_t degrees);

float CalcCosineDegrees_Wraparound(uint16_t degrees);

uint16_t CalcAngleRotationIdx(uint16_t degrees);

void MTRNG_SetSeed(uint32_t seed);

uint32_t MTRNG_Next();

void CreateAffineTransformationMatrix(Mtx22 *matrix, uint16_t degrees, float xScale, float yScale, uint8_t mode);
