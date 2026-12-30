#include <nitro/fx.h>

#include <limits.h>
#include <tgmath.h>


static fx32 fx_clamp32(const s64 v) {
    if (v > INT32_MAX) return INT32_MAX;
    if (v < INT32_MIN) return INT32_MIN;
    return (fx32) v;
}

static fx16 fx_clamp16(const s64 v) {
    if (v > INT16_MAX) return INT16_MAX;
    if (v < INT16_MIN) return INT16_MIN;
    return (fx16) v;
}

fx32 FX_MulFunc(const fx32 v1, const fx32 v2) {
    const double a = (f32) v1 / (f32) (1 << FX32_SHIFT);
    const double b = (f32) v2 / (f32) (1 << FX32_SHIFT);
    const s64 res = llrint(a * b * (f32)(1 << FX32_SHIFT));
    return fx_clamp32(res);
}

fx16 FX_SinIdx(const int idx) {
    double angle = ((f32) (uint16_t) idx / 65536.0) * (2.0 * M_PI);
    const s64 res = llrint(sin(angle) * (f32)(1 << FX16_SHIFT));
    return fx_clamp16(res);
}

fx16 FX_CosIdx(const int idx) {
    double angle = ((f32) (uint16_t) idx / 65536.0) * (2.0 * M_PI);
    const s64 res = llrint(cos(angle) * (f32)(1 << FX16_SHIFT));
    return fx_clamp16(res);
}

void VEC_Set(VecFx32 *a, fx32 x, fx32 y, fx32 z) {
    if (!a) return;
    a->x = x;
    a->y = y;
    a->z = z;
}

int FX_IAbs(int a) {
    if (a == INT_MIN) return INT_MAX; // avoid UB on -INT_MIN
    return (a < 0) ? -a : a;
}

fx32 FX_Sqrt(fx32 x) {
    if (x <= 0) return 0;
    double val = (double) x / (double) (1 << FX32_SHIFT);
    const s64 res = llrint(sqrt(val) * (double)(1 << FX32_SHIFT));
    return fx_clamp32(res);
}

fx32 FX_Inv(const fx32 denom) {
    if (denom == 0) return 0; // or FX32_MAX if your caller expects saturation
    const double val = (double) denom / (double) (1 << FX32_SHIFT);
    const s64 res = llrint((1.0 / val) * (double)(1 << FX32_SHIFT));
    return fx_clamp32(res);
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

    pDst->_00 = FX32_ONE;
    pDst->_01 = 0;
    pDst->_10 = 0;
    pDst->_11 = FX32_ONE;
}

void MTX_Rot22(MtxFx22 *pDst, const fx32 sinVal, const fx32 cosVal) {
    if (pDst == nullptr) return;

    pDst->_00 = cosVal;
    pDst->_01 = sinVal;
    pDst->_10 = -sinVal;
    pDst->_11 = cosVal;
}

void MTX_ScaleApply22(const MtxFx22 *pSrc, MtxFx22 *pDst, const fx32 x, const fx32 y) {
    if (pSrc == nullptr || pDst == nullptr) return;

    const fx32 m00 = FX_MulFunc(pSrc->_00, x);
    const fx32 m01 = FX_MulFunc(pSrc->_01, y);
    const fx32 m10 = FX_MulFunc(pSrc->_10, x);
    const fx32 m11 = FX_MulFunc(pSrc->_11, y);

    pDst->_00 = m00;
    pDst->_01 = m01;
    pDst->_10 = m10;
    pDst->_11 = m11;
}

#define VEC_FX32_SCALE (1u << FX32_SHIFT)

static fx32 vec_fx_clamp32(const s64 v) {
    if (v > INT32_MAX) return INT32_MAX;
    if (v < INT32_MIN) return INT32_MIN;
    return (fx32) v;
}

void VEC_Add(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab) {
    if (a == nullptr || b == nullptr || ab == nullptr) return;

    ab->x = vec_fx_clamp32((s64) a->x + (s64) b->x);
    ab->y = vec_fx_clamp32((s64) a->y + (s64) b->y);
    ab->z = vec_fx_clamp32((s64) a->z + (s64) b->z);
}

void VEC_Subtract(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab) {
    if (a == nullptr || b == nullptr || ab == nullptr) return;

    ab->x = vec_fx_clamp32((s64) a->x - (s64) b->x);
    ab->y = vec_fx_clamp32((s64) a->y - (s64) b->y);
    ab->z = vec_fx_clamp32((s64) a->z - (s64) b->z);
}

fx32 VEC_DotProduct(const VecFx32 *a, const VecFx32 *b) {
    if (a == nullptr || b == nullptr) return 0;

    const f32 ax = (f32) a->x / VEC_FX32_SCALE;
    const f32 ay = (f32) a->y / VEC_FX32_SCALE;
    const f32 az = (f32) a->z / VEC_FX32_SCALE;

    const f32 bx = (f32) b->x / VEC_FX32_SCALE;
    const f32 by = (f32) b->y / VEC_FX32_SCALE;
    const f32 bz = (f32) b->z / VEC_FX32_SCALE;

    const f32 dot = (ax * bx) + (ay * by) + (az * bz);
    return vec_fx_clamp32(llrint(dot * VEC_FX32_SCALE));
}

fx32 VEC_Mag(const VecFx32 *v) {
    if (v == nullptr) return 0;

    const f32 x = (f32) v->x / VEC_FX32_SCALE;
    const f32 y = (f32) v->y / VEC_FX32_SCALE;
    const f32 z = (f32) v->z / VEC_FX32_SCALE;

    const f32 sq_x = x * x;
    const f32 sq_y = y * y;
    const f32 sq_z = z * z;
    const f32 mag = sqrt(sq_x + sq_y + sq_z);
    return vec_fx_clamp32(llrint(mag * VEC_FX32_SCALE));
}

void VEC_MultAdd(fx32 a, const VecFx32 *v1, const VecFx32 *v2, VecFx32 *pDest) {
    if (v1 == nullptr || v2 == nullptr || pDest == nullptr) return;

    const fx32 x = vec_fx_clamp32((s64) FX_MulFunc(a, v1->x) + (s64) v2->x);
    const fx32 y = vec_fx_clamp32((s64) FX_MulFunc(a, v1->y) + (s64) v2->y);
    const fx32 z = vec_fx_clamp32((s64) FX_MulFunc(a, v1->z) + (s64) v2->z);

    pDest->x = x;
    pDest->y = y;
    pDest->z = z;
}

void VEC_Normalize(const VecFx32 *pSrc, VecFx32 *pDst) {
    if (pSrc == nullptr || pDst == nullptr) return;

    const f32 x = (f32) pSrc->x / VEC_FX32_SCALE;
    const f32 y = (f32) pSrc->y / VEC_FX32_SCALE;
    const f32 z = (f32) pSrc->z / VEC_FX32_SCALE;

    const f32 sq_x = x * x;
    const f32 sq_y = y * y;
    const f32 sq_z = z * z;
    const f32 len_sq = sq_x + sq_y + sq_z;
    if (len_sq == 0.0) {
        pDst->x = 0;
        pDst->y = 0;
        pDst->z = 0;
        return;
    }

    const f32 inv_len = 1.0 / sqrt(len_sq);
    pDst->x = vec_fx_clamp32(llrint(x * inv_len * VEC_FX32_SCALE));
    pDst->y = vec_fx_clamp32(llrint(y * inv_len * VEC_FX32_SCALE));
    pDst->z = vec_fx_clamp32(llrint(z * inv_len * VEC_FX32_SCALE));
}
