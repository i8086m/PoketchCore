#include <nnsys/snd/sndarc.h>


void NNS_SndArcInit(NNSSndArc *arc, const char *filePath, NNSSndHeapHandle heap, BOOL symbolLoadFlag) {
}


const NNSSndSeqParam *NNS_SndArcGetSeqParam(int seqNo) {
    return (const NNSSndSeqParam *){0};
}


const NNSSndArcBankInfo *NNS_SndArcGetBankInfo(int bankNo) {
    return (const NNSSndArcBankInfo *){0};
}

const NNSSndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(int waveArcNo) {
    return (const NNSSndArcWaveArcInfo *){0};
}


s32 NNS_SndArcReadFile(u32 fileId, void *buffer, s32 size, s32 offset) {
    return (s32){0};
}


u32 NNS_SndArcGetFileSize(u32 fileId) {
    return (u32){0};
}


void *NNS_SndArcGetFileAddress(u32 fileId) {
    return (void *){0};
}
