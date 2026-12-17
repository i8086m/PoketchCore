#include "heap.h"


#include <stdio.h>
#include <stdlib.h>


BOOL Heap_Create(enum HeapID parent, enum HeapID child, u32 size) {
    return TRUE;
}

BOOL Heap_CreateAtEnd(enum HeapID parent, enum HeapID child, u32 size) {
    return TRUE;
}

void Heap_Destroy(enum HeapID heapID) {
    printf("Heap_Destroy called for heapID=%d\n", heapID);
    // Nothing here
}


// TODO this is windows only. to be revisited
void *Heap_Alloc_Nitro(u32 size, u32 align) {
    return malloc(size);
}

// TODO this is windows only. to be revisited
void *Heap_Alloc(u32 heapID, u32 size) {
    return malloc(size);
}

// TODO this is windows only. to be revisited
void *Heap_AllocAtEnd(u32 heapID, u32 size) {
    return malloc(size);
}

// TODO this is windows only. to be revisited
void Heap_Free(void *ptr) {
    free(ptr);
}

// TODO this is windows only. to be revisited
void Heap_FreeExplicit(u32 heapID, void *ptr) {
    free(ptr);
}


BOOL GF_heap_c_dummy_return_true(u32 heapID) {
    return TRUE;
}
