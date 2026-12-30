#include "heap.h"
#include <stdlib.h>

// Combined size of HEAP_SIZE_POKETCH_APP and HEAP_SIZE_POKETCH_MAIN
// Possibly will fit in a smaller one but not by much
#define HEAP_SIZE_POKETCH 0x18000 // 96KiB

void *Heap_Alloc(u32 size) {
    return malloc(size);
}

void Heap_Free(void *ptr) {
    free(ptr);
}
