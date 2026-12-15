#include <stdint.h>
#include <nitro/fx/fx.h>

fx32 FX_MulFunc(fx32 v1, fx32 v2) {
    return (fx32)(((int64_t)v1 * (int64_t)v2 + (1 << 11)) >> 12);
}