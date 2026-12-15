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
