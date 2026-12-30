#include <nitro/fx.h>

#include <limits.h>
#include <tgmath.h>


float FX_MulFunc(const float v1, const float v2) {
    return v1 * v2;
}

float FX_SinIdx(const int idx) {
    double angle = ((f32) (uint16_t) idx / 65536.0) * (2.0 * M_PI);
    return sin(angle);
}

float FX_CosIdx(const int idx) {
    double angle = ((f32) (uint16_t) idx / 65536.0) * (2.0 * M_PI);
    return cos(angle);
}

void VEC_Set(VecFx32 *a, float x, float y, float z) {
    if (!a) return;
    a->x = x;
    a->y = y;
    a->z = z;
}

int FX_IAbs(int a) {
    if (a == INT_MIN) return INT_MAX; // avoid UB on -INT_MIN
    return (a < 0) ? -a : a;
}

float FX_Sqrt(float x) {
    if (x <= 0) return 0;
    return sqrt(x);
}

float FX_Inv(const float denom) {
    if (denom == 0.0f) return 0.0f;
    return 1.0f / denom;
}

// Quasi DS coprocessor divider state
static s64 g_cp_div_quot = 0;
static s64 g_cp_div_rem = 0;

void CP_SetDiv32_32(const u32 numer, const u32 denom) {
    if (denom == 0) {
        g_cp_div_quot = 0;
        g_cp_div_rem = 0;
        return;
    }
    g_cp_div_quot = (s64) ((s32) numer / (s32) denom);
    g_cp_div_rem = (s64) ((s32) numer % (s32) denom);
}

void CP_SetDiv64_32(const u64 numer, const u32 denom) {
    if (denom == 0) {
        g_cp_div_quot = 0;
        g_cp_div_rem = 0;
        return;
    }
    g_cp_div_quot = (s64) numer / (s64) denom;
    g_cp_div_rem = (s64) numer % (s64) denom;
}

void CP_SetDiv64_64(const u64 numer, const u64 denom) {
    if (denom == 0) {
        g_cp_div_quot = 0;
        g_cp_div_rem = 0;
        return;
    }
    g_cp_div_quot = (s64) (numer / denom);
    g_cp_div_rem = (s64) (numer % denom);
}

s64 CP_GetDivResult64() {
    return g_cp_div_quot;
}

s32 CP_GetDivResult32() {
    return (s32) g_cp_div_quot;
}

s64 CP_GetDivRemainder64() {
    return g_cp_div_rem;
}

s32 CP_GetDivRemainder32() {
    return (s32) g_cp_div_rem;
}

void MTX_Identity22(MtxFx22 *pDst) {
    if (pDst == nullptr) return;

    pDst->_00 = 1.0f;
    pDst->_01 = 0;
    pDst->_10 = 0;
    pDst->_11 = 1.0f;
}

void MTX_Rot22(MtxFx22 *pDst, const float sinVal, const float cosVal) {
    if (pDst == nullptr) return;

    pDst->_00 = cosVal;
    pDst->_01 = sinVal;
    pDst->_10 = -sinVal;
    pDst->_11 = cosVal;
}

void MTX_ScaleApply22(const MtxFx22 *pSrc, MtxFx22 *pDst, const float x, const float y) {
    if (pSrc == nullptr || pDst == nullptr) return;

    const float m00 = FX_MulFunc(pSrc->_00, x);
    const float m01 = FX_MulFunc(pSrc->_01, y);
    const float m10 = FX_MulFunc(pSrc->_10, x);
    const float m11 = FX_MulFunc(pSrc->_11, y);

    pDst->_00 = m00;
    pDst->_01 = m01;
    pDst->_10 = m10;
    pDst->_11 = m11;
}



void VEC_Add(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab) {
    if (a == nullptr || b == nullptr || ab == nullptr) return;

    ab->x = a->x + b->x;
    ab->y = a->y + b->y;
    ab->z = a->z + b->z;
}

void VEC_Subtract(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab) {
    if (a == nullptr || b == nullptr || ab == nullptr) return;

    ab->x = a->x - b->x;
    ab->y = a->y - b->y;
    ab->z = a->z - b->z;
}

float VEC_DotProduct(const VecFx32 *a, const VecFx32 *b) {
    if (a == nullptr || b == nullptr) return 0.0f;

    return (a->x * b->x) +
           (a->y * b->y) +
           (a->z * b->z);
}

float VEC_Mag(const VecFx32 *v) {
    if (v == nullptr) return 0.0f;

    return sqrtf(
        v->x * v->x +
        v->y * v->y +
        v->z * v->z
    );
}

void VEC_MultAdd(float a, const VecFx32 *v1, const VecFx32 *v2, VecFx32 *pDest) {
    if (v1 == nullptr || v2 == nullptr || pDest == nullptr) return;

    const float x = a * v1->x + v2->x;
    const float y = a * v1->y + v2->y;
    const float z = a * v1->z + v2->z;

    pDest->x = x;
    pDest->y = y;
    pDest->z = z;
}

void VEC_Normalize(const VecFx32 *pSrc, VecFx32 *pDst) {
    if (pSrc == nullptr || pDst == nullptr) return;

    const f32 len_sq =
        pSrc->x * pSrc->x +
        pSrc->y * pSrc->y +
        pSrc->z * pSrc->z;

    if (len_sq == 0.0f) {
        pDst->x = 0.0f;
        pDst->y = 0.0f;
        pDst->z = 0.0f;
        return;
    }

    const f32 inv_len = 1.0f / sqrtf(len_sq);

    pDst->x = pSrc->x * inv_len;
    pDst->y = pSrc->y * inv_len;
    pDst->z = pSrc->z * inv_len;
}
