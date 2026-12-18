#include <tgmath.h>
#include <nitro/nitro/fx/fx_vec.h>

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
