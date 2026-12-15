#include <nnsys/snd/waveout.h>


NNSSndWaveOutHandle NNS_SndWaveOutAllocChannel(int chNo) {
    return (NNSSndWaveOutHandle){0};
}

void NNS_SndWaveOutFreeChannel(NNSSndWaveOutHandle handle) {
}

BOOL NNS_SndWaveOutStart(NNSSndWaveOutHandle handle, NNSSndWaveFormat format, const void *dataaddr, BOOL loopFlag, int loopStartSample, int samples,
                         int sampleRate, int volume, int speed, int pan) {
    return (BOOL){0};
}

void NNS_SndWaveOutStop(NNSSndWaveOutHandle handle) {
}

void NNS_SndWaveOutSetVolume(NNSSndWaveOutHandle handle, int volume) {
}

void NNS_SndWaveOutSetSpeed(NNSSndWaveOutHandle handle, int speed) {
}

void NNS_SndWaveOutSetPan(NNSSndWaveOutHandle handle, int pan) {
}

BOOL NNS_SndWaveOutIsPlaying(NNSSndWaveOutHandle handle) {
    return (BOOL){0};
}
