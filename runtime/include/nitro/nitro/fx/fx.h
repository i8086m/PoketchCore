#pragma once


#include <nitro/types.h>

typedef s32 fx32;
#define FX32_SHIFT          12
#define FX32_INT_SIZE       19
#define FX32_DEC_SIZE       12

#define FX32_INT_MASK       0x7ffff000
#define FX32_DEC_MASK       0x00000fff
#define FX32_SIGN_MASK      0x80000000

#define FX32_MAX            ((fx32)0x7fffffff)
#define FX32_MIN            ((fx32)0x80000000)

#define FX_MUL(v1, v2)       FX32_CAST(((fx64)(v1) * (v2) + 0x800LL) >> FX32_SHIFT)
#define FX_MUL32x64C(v1, v2) FX32_CAST(((v2) * (v1) + 0x80000000LL) >> 32)

#define FX_FX32_TO_F32(x)    ((f32)((x) / (f32)(1 << FX32_SHIFT)))

#define FX_F32_TO_FX32(x)    ((fx32)(((x) > 0) ? \
                                     ((x) * (1 << FX32_SHIFT) + 0.5f) : \
                                     ((x) * (1 << FX32_SHIFT) - 0.5f)))

#define FX32_CONST(x)        FX_F32_TO_FX32(x)

typedef s64 fx64;

#define FX64_SHIFT          12
#define FX64_INT_SIZE       51
#define FX64_DEC_SIZE       12

#define FX64_INT_MASK       ((fx64)0x7ffffffffffff000)
#define FX64_DEC_MASK       ((fx64)0x0000000000000fff)
#define FX64_SIGN_MASK      ((fx64)0x8000000000000000)

#define FX64_MAX            ((fx64)0x7fffffffffffffff)
#define FX64_MIN            ((fx64)0x8000000000000000)

#define FX_FX64_TO_F32(x)   ((f32)((x) / (f32)(1 << FX64_SHIFT)))

#define FX_F32_TO_FX64(x)   ((fx64)(((x) > 0) ? \
                                    ((x) * (1 << FX32_SHIFT) + 0.5f) : \
                                    ((x) * (1 << FX32_SHIFT) - 0.5f)))

#define FX64_CONST(x)       FX_F32_TO_FX64(x)

typedef s64 fx64c;
#define FX64C_SHIFT          32
#define FX64C_INT_SIZE       31
#define FX64C_DEC_SIZE       32

#define FX64C_INT_MASK       ((fx64c)0x7fffffff00000000)
#define FX64C_DEC_MASK       ((fx64c)0x00000000ffffffff)
#define FX64C_SIGN_MASK      ((fx64c)0x8000000000000000)

#define FX64C_MAX            ((fx64c)0x7fffffffffffffff)
#define FX64C_MIN            ((fx64c)0x8000000000000000)

#define FX_FX64C_TO_F32(x)   ((f32)((x) / (f32)((fx64c)1 << FX64C_SHIFT)))
#define FX_F32_TO_FX64C(x)   ((fx64c)(((x) > 0) ? \
                                      ((x) * ((fx64c)1 << FX64C_SHIFT) + 0.5f) : \
                                      ((x) * ((fx64c)1 << FX64C_SHIFT) - 0.5f)))

#define FX64C_CONST(x)      FX_F32_TO_FX64C(x)

typedef s16 fx16;

#define FX16_SHIFT          12
#define FX16_INT_SIZE       3
#define FX16_DEC_SIZE       12

#define FX16_INT_MASK       0x7000
#define FX16_DEC_MASK       0x0fff
#define FX16_SIGN_MASK      0x8000

#define FX16_MAX            ((fx16)0x7fff)

#define FX16_MIN            ((fx16)0x8000)

#define FX_FX16_TO_F32(x)    ((f32)((x) / (f32)(1 << FX16_SHIFT)))

#define FX_F32_TO_FX16(x)    ((fx16)(((x) > 0) ? \
                                     (fx16)((x) * (1 << FX16_SHIFT) + 0.5f) : \
                                     (fx16)((x) * (1 << FX16_SHIFT) - 0.5f)))

#define FX16_CONST(x)       FX_F32_TO_FX16(x)


#define FX_Mul(v1, v2) FX_MulFunc(v1, v2)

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


void VEC_Set(VecFx32 *a, fx32 x, fx32 y, fx32 z);

fx32 FX_MulFunc(fx32 v1, fx32 v2);

fx16 FX_SinIdx(int idx);

fx16 FX_CosIdx(int idx);

int FX_IAbs(int a);
