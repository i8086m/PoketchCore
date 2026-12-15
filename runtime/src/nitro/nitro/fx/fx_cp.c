#include <stdint.h>
#include <tgmath.h>
#include <nitro/fx/fx_cp.h>


fx32 FX_Sqrt(fx32 x) {
    if (x <= 0) {
        return 0;
    }
    // Shift left by 12 before sqrt so the result stays in 1.19.12 format:
    // sqrt(x * 2^12) == sqrt(x / 2^12) * 2^12
    return (fx32)sqrt((double)((int64_t)x << FX32_SHIFT));
}

fx32 FX_Inv(fx32 denom) {
    if (denom == 0) {
        return 0;
    }
    // 1.0 in 1.19.12 is (1 << 12). Dividing in 24-bit shifted space yields 1.19.12:
    // (1 << 24) / denom == (1.0 / (denom / 2^12)) * 2^12
    return (fx32)(((int64_t)1 << (FX32_SHIFT * 2)) / denom);
}