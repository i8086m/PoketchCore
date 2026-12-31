#include "platinum/math_util.h"


float CalcSineDegrees(uint16_t degrees) {
    if (degrees >= 360) {
        return 0;
    }

    return SinIdx(CalcAngleRotationIdx(degrees));
}

float CalcCosineDegrees(uint16_t degrees) {
    if (degrees >= 360) {
        return 0;
    }

    return CosIdx(CalcAngleRotationIdx(degrees));
}

float CalcSineDegrees_Wraparound(uint16_t degrees) {
    degrees %= 360;
    return CalcSineDegrees(degrees);
}

float CalcCosineDegrees_Wraparound(uint16_t degrees) {
    degrees %= 360;
    return CalcCosineDegrees(degrees);
}

uint16_t CalcAngleRotationIdx(uint16_t degrees) {
    if (degrees >= 360) {
        return 0;
    }

    return (uint16_t) ((degrees * 65536 + 180) / 360);
}

static uint32_t sLCRNGState;

// Matsumoto, M. & Nishimura, T. 1998. "Mersenne Twister: A 623-Dimensionally Equidistributed Uniform Pseudo-Random Number Generator."
#define MT19937_N 624 // degree of recurrence (number of total words)
#define MT19937_M 397 // middle word offset
#define MT19937_W 32 // word size (number of bits)
#define MT19937_R 31 // separation point of a single word; number of bits of the lower bitmask
#define MT19937_F 1812433253 // additional initialization constant
#define MT19937_A 0x9908B0DF // coefficient of the rational normal form twist matrix
#define MT19937_B 0x9D2C5680 // tempering bitmask
#define MT19937_C 0xEFC60000 // tempering bitmask
#define MT19937_S 7 // tempering bitshift (masked against B)
#define MT19937_T 15 // tempering bitshift (masked against C)
#define MT19937_U 11 // tempering bitshift (not masked)
#define MT19937_L 18 // tempering bitshift (not masked)

#define MT19937_UMASK        (0xFFFFFFFF << MT19937_R)
#define MT19937_LMASK        (0xFFFFFFFF >> (MT19937_W - MT19937_R))
#define MT19937_DEFAULT_SEED 5489

static uint32_t sMTRNGState[MT19937_N];
static int sMTRNGIndex = MT19937_N + 1;
static uint32_t sMTRNGXor[2] = {0, MT19937_A};

void MTRNG_SetSeed(uint32_t seed) {
    sMTRNGState[0] = seed;
    for (sMTRNGIndex = 1; sMTRNGIndex < MT19937_N; sMTRNGIndex++) {
        sMTRNGState[sMTRNGIndex] = MT19937_F * (sMTRNGState[sMTRNGIndex - 1] ^ (sMTRNGState[sMTRNGIndex - 1] >> (MT19937_W - 2))) + sMTRNGIndex;
    }
}

uint32_t MTRNG_Next() {
    uint32_t result;
    if (sMTRNGIndex >= MT19937_N) {
        if (sMTRNGIndex == MT19937_N + 1) {
            MTRNG_SetSeed(MT19937_DEFAULT_SEED);
        }

        int i;
        for (i = 0; i < MT19937_N - MT19937_M; i++) {
            result = (sMTRNGState[i] & MT19937_UMASK) | (sMTRNGState[i + 1] & MT19937_LMASK);
            sMTRNGState[i] = sMTRNGState[i + MT19937_M] ^ (result >> 1) ^ sMTRNGXor[result & 1];
        }
        for (; i < MT19937_N - 1; i++) {
            result = (sMTRNGState[i] & MT19937_UMASK) | (sMTRNGState[i + 1] & MT19937_LMASK);
            sMTRNGState[i] = sMTRNGState[i + (MT19937_M - MT19937_N)] ^ (result >> 1) ^ sMTRNGXor[result & 1];
        }

        result = (sMTRNGState[MT19937_N - 1] & MT19937_UMASK) | (sMTRNGState[0] & MT19937_LMASK);
        sMTRNGState[MT19937_N - 1] = sMTRNGState[MT19937_M - 1] ^ (result >> 1) ^ sMTRNGXor[result & 1];
        sMTRNGIndex = 0;
    }

    result = sMTRNGState[sMTRNGIndex++];
    result ^= (result >> MT19937_U);
    result ^= (result << MT19937_S) & MT19937_B;
    result ^= (result << MT19937_T) & MT19937_C;
    result ^= (result >> MT19937_L);

    return result;
}

void CreateAffineTransformationMatrix(Mtx22 *matrix, uint16_t degrees, float xScale, float yScale, uint8_t mode) {
    if (mode == AFFINE_MODE_MAX_256) {
        degrees = (uint32_t) (0xFFFF * degrees) >> 8;
    } else if (mode == AFFINE_MODE_MAX_360) {
        degrees = (uint32_t) (0xFFFF * degrees) / 360;
    }

    MTX_Rot22(matrix, SinIdx(degrees), CosIdx(degrees));
    MTX_ScaleApply22(matrix, matrix, xScale, yScale);
}
