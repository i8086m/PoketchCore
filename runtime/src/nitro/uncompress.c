#include <nitro/uncompress.h>


void MI_UncompressLZ8(const void *srcp, void *destp) {
    const uint8_t *src = srcp;
    uint8_t *dst = destp;

    const uint32_t decompSize = MI_GetUncompressedSize(src);
    src += 4;

    uint32_t dstPos = 0;
    while (dstPos < decompSize) {
        const uint8_t flags = *src++;
        for (int i = 0; i < 8 && dstPos < decompSize; i++) {
            if (flags & (0x80 >> i)) {
                const uint8_t b1 = *src++;
                const uint8_t b2 = *src++;
                const uint32_t length = ((b1 >> 4) & 0x0F) + 3;
                const uint32_t disp = (((b1 & 0x0F) << 8) | b2) + 1;

                for (uint32_t j = 0; j < length && dstPos < decompSize; j++) {
                    dst[dstPos] = dst[dstPos - disp];
                    dstPos++;
                }
            } else {
                dst[dstPos++] = *src++;
            }
        }
    }
}

uint32_t MI_GetUncompressedSize(const void *srcp) {
    return *(uint32_t *) srcp >> 8;
}
