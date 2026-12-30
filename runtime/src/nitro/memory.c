#include <string.h>
#include <nitro/memory.h>


// CPU Copy (8, 16, 32)

void MI_CpuCopy8(const void *src, void *dest, const uint32_t size) {
    if (src == nullptr || dest == nullptr || size == 0u) return;
    memcpy(dest, src, size);
}

void MI_CpuCopy16(const void *src, void *dest, const uint32_t size) {
    if (src == nullptr || dest == nullptr || size == 0u) return;
    const size_t aligned_bytes = (size & ~(sizeof(uint16_t) - 1u));
    if (aligned_bytes != 0u) {
        memcpy(dest, src, aligned_bytes);
    }
}

void MI_CpuCopy32(const void *src, void *dest, const uint32_t size) {
    if (src == nullptr || dest == nullptr || size == 0u) return;
    const size_t aligned_bytes = size & ~(sizeof(uint32_t) - 1u);
    if (aligned_bytes != 0u) {
        memcpy(dest, src, aligned_bytes);
    }
}

// CPU Fill (16, 32)

void MI_CpuFill16(void *dest, const uint16_t data, const uint32_t size) {
    if (dest == nullptr || size == 0u) return;
    const size_t count = size / sizeof(uint16_t);
    uint16_t *dst = dest;
    for (size_t i = 0; i < count; ++i) {
        dst[i] = data;
    }
}

void MI_CpuFill32(void *dest, uint32_t data, uint32_t size) {
    if (dest == nullptr || size == 0u) return;
    const size_t count = (size / sizeof(uint32_t));
    uint32_t *dst = dest;
    for (size_t i = 0; i < count; ++i) {
        dst[i] = data;
    }
}
