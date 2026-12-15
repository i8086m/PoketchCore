#include <stdint.h>
#include <nitro/fx/fx_vec.h>


static fx32 fx_mul_round(fx32 a, fx32 b) {
    return (fx32)(((int64_t)a * (int64_t)b + (1 << 11)) >> 12);
}

void VEC_Add(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab) {
    ab->x = a->x + b->x;
    ab->y = a->y + b->y;
    ab->z = a->z + b->z;
}

void VEC_Subtract(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab) {
    ab->x = a->x - b->x;
    ab->y = a->y - b->y;
    ab->z = a->z - b->z;
}

fx32 VEC_DotProduct(const VecFx32 *a, const VecFx32 *b) {
    int64_t dot = (int64_t)a->x * b->x +
                  (int64_t)a->y * b->y +
                  (int64_t)a->z * b->z;
    return (fx32)((dot + (1 << 11)) >> 12);
}

fx32 VEC_Mag(const VecFx32 *v) {

    int64_t magSq = (int64_t)v->x * v->x +
                    (int64_t)v->y * v->y +
                    (int64_t)v->z * v->z;
    if (magSq <= 0) {
        return 0;
    }
    return (fx32)sqrt((double)magSq);
}

void VEC_Normalize(const VecFx32 *pSrc, VecFx32 *pDst) {
    int64_t magSq = (int64_t)pSrc->x * pSrc->x +
                    (int64_t)pSrc->y * pSrc->y +
                    (int64_t)pSrc->z * pSrc->z;
    if (magSq <= 0) {
        pDst->x = 0;
        pDst->y = 0;
        pDst->z = 0;
        return;
    }

    double mag = sqrt((double)magSq);
    pDst->x = (fx32)(((double)pSrc->x * 4096.0) / mag);
    pDst->y = (fx32)(((double)pSrc->y * 4096.0) / mag);
    pDst->z = (fx32)(((double)pSrc->z * 4096.0) / mag);
}

void VEC_MultAdd(fx32 a, const VecFx32 *v1, const VecFx32 *v2, VecFx32 *pDest) {
    pDest->x = fx_mul_round(a, v1->x) + v2->x;
    pDest->y = fx_mul_round(a, v1->y) + v2->y;
    pDest->z = fx_mul_round(a, v1->z) + v2->z;
}
