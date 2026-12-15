#pragma once

#include <nitro/types.h>


typedef struct NNSSndHeap *NNSSndHeapHandle;

NNSSndHeapHandle NNS_SndHeapCreate(void *startAddress, u32 size);

int NNS_SndHeapSaveState(NNSSndHeapHandle heap);

void NNS_SndHeapLoadState(NNSSndHeapHandle heap, int level);
