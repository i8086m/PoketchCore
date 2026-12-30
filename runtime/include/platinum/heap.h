#pragma once

#include "constants/heap.h"

void *Heap_Alloc(u32 size);

void Heap_Free(void *ptr);
