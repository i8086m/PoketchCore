#pragma once

#include <nitro/types.h>
#include <nnsys/snd/heap.h>


BOOL NNS_SndArcLoadGroup(int groupNo, NNSSndHeapHandle heap);

BOOL NNS_SndArcLoadSeq(int seqNo, NNSSndHeapHandle heap);

BOOL NNS_SndArcLoadSeqArc(int seqArcNo, NNSSndHeapHandle heap);

BOOL NNS_SndArcLoadBank(int bankNo, NNSSndHeapHandle heap);

BOOL NNS_SndArcLoadWaveArc(int waveArcNo, NNSSndHeapHandle heap);

BOOL NNS_SndArcLoadSeqEx(int seqNo, u32 loadFlag, NNSSndHeapHandle heap);

BOOL NNS_SndArcLoadBankEx(int bankNo, u32 loadFlag, NNSSndHeapHandle heap);
