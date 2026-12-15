#include <nitro/mi/memory.h>


void MIi_CpuClear16(u16 data, void *destp, u32 size) {
    u16 *dest = (u16 *)destp;
    u32 count = size / 2;
    for (u32 i = 0; i < count; i++) {
        dest[i] = data;
    }
}

void MIi_CpuCopy16(const void *srcp, void *destp, u32 size) {
    memcpy(destp, srcp, size & ~1u);
}

void MIi_CpuClear32(u32 data, void *destp, u32 size) {
    u32 *dest = (u32 *)destp;
    u32 count = size / 4;
    for (u32 i = 0; i < count; i++) {
        dest[i] = data;
    }
}

void MIi_CpuCopy32(const void *srcp, void *destp, u32 size) {
    memcpy(destp, srcp, size & ~3u);
}

void MI_CpuFill8(void *dest, u8 data, u32 size) {
    memset(dest, data, size);
}

void MIi_CpuClearFast(u32 data, void *destp, u32 size) {
    u32 *dest = (u32 *)destp;
    u32 count = (size & ~3u) / 4;
    for (u32 i = 0; i < count; i++) {
        dest[i] = data;
    }
}

void MIi_CpuCopyFast(const void *srcp, void *destp, u32 size) {
    memcpy(destp, srcp, size & ~3u);
}

void MI_CpuCopy8(const void *src, void *dest, u32 size) {
    memcpy(dest, src, size);
}