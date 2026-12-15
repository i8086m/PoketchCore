#pragma once

#include <nnsys.h>

#include "constants/heap.h"

typedef struct HeapParam {
    u32 size; // maximum size of the heap
    OSArenaId arena; // where to allocate the heap from
} HeapParam;

BOOL Heap_Create(enum HeapID parent, enum HeapID child, u32 size);

BOOL Heap_CreateAtEnd(enum HeapID parent, enum HeapID child, u32 size);

void Heap_Destroy(enum HeapID heapID);

void *Heap_Alloc_Nitro(u32 size, u32 align);

void *Heap_Alloc(u32 heapID, u32 size);

void *Heap_AllocAtEnd(u32 heapID, u32 size);

void Heap_Free(void *ptr);

void Heap_FreeExplicit(u32 heapID, void *ptr);

BOOL GF_heap_c_dummy_return_true(u32 heapID);


