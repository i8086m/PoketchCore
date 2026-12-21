#include <string.h>
#include <nitro/mi/memory.h>


// CPU Copy (8, 16, 32, FAST32)

void MI_CpuCopy8(const void *src, void *dest, const u32 size) {
    if (src == nullptr || dest == nullptr || size == 0u) return;
    memcpy(dest, src, size);
}

void MI_CpuCopy16(const void *src, void *dest, const u32 size) {
    if (src == nullptr || dest == nullptr || size == 0u) return;
    const size_t aligned_bytes = (size & ~(sizeof(u16) - 1u));
    if (aligned_bytes != 0u) {
        memcpy(dest, src, aligned_bytes);
    }
}

void MI_CpuCopy32(const void *src, void *dest, const u32 size) {
    if (src == nullptr || dest == nullptr || size == 0u) return;
    const size_t aligned_bytes = size & ~(sizeof(u32) - 1u);
    if (aligned_bytes != 0u) {
        memcpy(dest, src, aligned_bytes);
    }
}

void MI_CpuCopyFast(const void *src, void *dest, const u32 size) {
    MI_CpuCopy32(src, dest, size);
}

// CPU Clear (8, 16, 32)

void MI_CpuClear8(void *dest, const u32 size) {
    if (dest == nullptr || size == 0u) return;
    memset(dest, 0, size);
}

void MI_CpuClear16(void *dest, const u32 size) {
    MI_CpuFill16(dest, 0, size);
}

void MI_CpuClear32(void *dest, const u32 size) {
    MI_CpuFillFast(dest, 0, size);
}

// CPU Fill (16, 32, FAST32)

void MI_CpuFill16(void *dest, const u16 data, const u32 size) {
    if (dest == nullptr || size == 0u) return;
    const size_t count = size / sizeof(u16);
    u16 *dst = dest;
    for (size_t i = 0; i < count; ++i) {
        dst[i] = data;
    }
}

void MI_CpuFill32(void *dest, u32 data, u32 size) {
    if (dest == nullptr || size == 0u) return;
    const size_t count = (size / sizeof(u32));
    u32 *dst = dest;
    for (size_t i = 0; i < count; ++i) {
        dst[i] = data;
    }
}

void MI_CpuFillFast(void *dest, const u32 data, const u32 size) {
    MI_CpuFill32(dest, data, size);
}
