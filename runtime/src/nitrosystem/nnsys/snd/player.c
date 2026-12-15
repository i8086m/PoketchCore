#include <nnsys/snd/player.h>


void NNS_SndPlayerStopSeq(NNSSndHandle *handle, int fadeFrame) {
}

void NNS_SndPlayerStopSeqByPlayerNo(int playerNo, int fadeFrame) {
}

void NNS_SndPlayerStopSeqBySeqNo(int seqNo, int fadeFrame) {
}


void NNS_SndPlayerStopSeqAll(int fadeFrame) {
}

void NNS_SndPlayerPause(NNSSndHandle *handle, BOOL flag) {
}


void NNS_SndPlayerSetTempoRatio(NNSSndHandle *handle, int ratio) {
}


void NNS_SndPlayerSetInitialVolume(NNSSndHandle *handle, int volume) {
}

void NNS_SndPlayerMoveVolume(NNSSndHandle *handle, int targetVolume, int frames) {
}


void NNS_SndPlayerSetTrackPitch(NNSSndHandle *handle, u16 trackBitMask, int pitch) {
}

void NNS_SndPlayerSetTrackPan(NNSSndHandle *handle, u16 trackBitMask, int pan) {
}


u32 NNS_SndPlayerGetTick(NNSSndHandle *handle) {
    return (u32){0};
}

int NNS_SndPlayerCountPlayingSeqByPlayerNo(int playerNo) {
    return (int){0};
}


int NNS_SndPlayerGetSeqNo(NNSSndHandle *handle) {
    return (int){0};
}


void NNS_SndPlayerSetPlayerVolume(int playerNo, int volume) {
}


void NNS_SndPlayerSetAllocatableChannel(int playerNo, u32 chBitFlag) {
}


void NNS_SndHandleInit(NNSSndHandle *handle) {
}

void NNS_SndHandleReleaseSeq(NNSSndHandle *handle) {
}
