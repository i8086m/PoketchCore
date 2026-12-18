#include <nitro/nitro/fx/fx.h>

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
