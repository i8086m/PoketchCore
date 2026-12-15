#pragma once

#include <nitro/fx/fx.h>

void VEC_MultAdd(fx32 a, const VecFx32 *v1, const VecFx32 *v2, VecFx32 *pDest);

fx32 VEC_Mag(const VecFx32 *v);


void VEC_Subtract(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab);


void VEC_Normalize(const VecFx32 *pSrc, VecFx32 *pDst);


fx32 VEC_DotProduct(const VecFx32 *a, const VecFx32 *b);


void VEC_Add(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab);
