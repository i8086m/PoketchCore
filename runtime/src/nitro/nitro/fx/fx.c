#include <nitro/nitro/fx/fx.h>

fx32 FX_MulFunc(fx32 v1, fx32 v2) {
    return 0;
}

fx16 FX_SinIdx(int idx) {
    return 0;
}

fx16 FX_CosIdx(int idx) {
    return 0;
}

void VEC_Set(VecFx32 *a, fx32 x, fx32 y, fx32 z) {
    a->x = x;
    a->y = y;
    a->z = z;
}

int FX_IAbs(int a) {
    return (a < 0) ? -a : a;
}

fx32 FX_Sqrt(fx32 x) {
    return 0;
}

fx32 FX_Inv(fx32 denom) {
    return 0;
}

void CP_SetDiv32_32(u32 numer, u32 denom) {
}

void CP_SetDiv64_32(u64 numer, u32 denom) {
}

void CP_SetDiv64_64(u64 numer, u64 denom) {
}

s64 CP_GetDivResult64() {
    return 0;
}

s32 CP_GetDivResult32() {
    return 0;
}


s64 CP_GetDivRemainder64() {
    return 0;
}

s32 CP_GetDivRemainder32() {
    return 0;
}
