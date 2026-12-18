#include <nitro/nitro/mi/uncompress.h>


void MI_UncompressLZ8(const void *srcp, void *destp) {
    const u8 *src = srcp;
    u8 *dst = destp;

    const u32 decompSize = MI_GetUncompressedSize(src);
    src += 4;

    u32 dstPos = 0;
    while (dstPos < decompSize) {
        const u8 flags = *src++;
        for (int i = 0; i < 8 && dstPos < decompSize; i++) {
            if (flags & (0x80 >> i)) {
                const u8 b1 = *src++;
                const u8 b2 = *src++;
                const u32 length = ((b1 >> 4) & 0x0F) + 3;
                const u32 disp = (((b1 & 0x0F) << 8) | b2) + 1;

                for (u32 j = 0; j < length && dstPos < decompSize; j++) {
                    dst[dstPos] = dst[dstPos - disp];
                    dstPos++;
                }
            } else {
                dst[dstPos++] = *src++;
            }
        }
    }
}

u32 MI_GetUncompressedSize(const void *srcp) {
    return *(u32 *) srcp >> 8;
}
