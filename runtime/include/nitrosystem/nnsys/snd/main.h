#ifndef NNS_SND_MAIN_H_
#define NNS_SND_MAIN_H_

#include <nitro/snd.h>

#include <nnsys/snd/config.h>

#ifdef __cplusplus
extern "C" {
#endif

void NNS_SndInit();
void NNS_SndMain();

void NNS_SndStopSoundAll();
void NNS_SndStopChannelAll();
void NNS_SndSetMasterVolume(int volume);
void NNS_SndSetMonoFlag(BOOL flag);

BOOL NNS_SndUpdateDriverInfo();
BOOL NNS_SndReadDriverChannelInfo(int chNo, SNDChannelInfo * info);

BOOL NNSi_SndReadDriverPlayerInfo(int playerNo, SNDPlayerInfo * info);
BOOL NNSi_SndReadDriverTrackInfo(int playerNo, int trackNo, SNDTrackInfo * info);

NNS_SND_INLINE void NNS_SndBeginSleep () {
}
NNS_SND_INLINE void NNS_SndEndSleep () {
}

#ifdef __cplusplus
}
#endif

#endif
