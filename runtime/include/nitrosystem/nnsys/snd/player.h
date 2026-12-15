#pragma once

#include <nitro/types.h>
#include <nnsys/snd/heap.h>


typedef struct NNSSndHandle {
    struct NNSSndSeqPlayer *player;
} NNSSndHandle;


void NNS_SndPlayerStopSeq(NNSSndHandle *handle, int fadeFrame);

void NNS_SndPlayerStopSeqByPlayerNo(int playerNo, int fadeFrame);

void NNS_SndPlayerStopSeqBySeqNo(int seqNo, int fadeFrame);

void NNS_SndPlayerStopSeqBySeqArcNo(int seqArcNo, int fadeFrame);

void NNS_SndPlayerStopSeqBySeqArcIdx(int seqArcNo, int index, int fadeFrame);

void NNS_SndPlayerStopSeqAll(int fadeFrame);

void NNS_SndPlayerPause(NNSSndHandle *handle, BOOL flag);

void NNS_SndPlayerPauseByPlayerNo(int playerNo, BOOL flag);

void NNS_SndPlayerPauseAll(BOOL flag);

void NNS_SndPlayerSetTempoRatio(NNSSndHandle *handle, int ratio);

void NNS_SndPlayerSetVolume(NNSSndHandle *handle, int volume);

void NNS_SndPlayerSetInitialVolume(NNSSndHandle *handle, int volume);

void NNS_SndPlayerMoveVolume(NNSSndHandle *handle, int targetVolume, int frames);

void NNS_SndPlayerSetPlayerPriority(NNSSndHandle *handle, int priority);

void NNS_SndPlayerSetChannelPriority(NNSSndHandle *handle, int priority);

void NNS_SndHandleReleaseSeq(NNSSndHandle *handle);

void NNS_SndPlayerSetTrackPan(NNSSndHandle *handle, u16 trackBitMask, int pan);

void NNS_SndHandleInit(NNSSndHandle *handle);
