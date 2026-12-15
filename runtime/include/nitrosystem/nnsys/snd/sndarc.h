#pragma once

#include <nitro/types.h>
#include <nnsys/snd/seqdata.h>
#include <nitro/os.h>
#include <nnsys/snd/heap.h>
#include <nitro/snd/common/data.h>

#define NNS_SND_ARC_BANK_TO_WAVEARC_NUM    4

typedef struct NNSSndArcHeader {
    struct SNDBinaryFileHeader fileHeader;
    u32 symbolDataOffset;
    u32 symbolDataSize;
    u32 infoOffset;
    u32 infoSize;
    u32 fatOffset;
    u32 fatSize;
    u32 fileImageOffset;
    u32 fileImageSize;
} NNSSndArcHeader;

typedef struct NNSSndArc {
    NNSSndArcHeader header;
    BOOL file_open;
    struct NNSSndArcFat *fat;
    struct NNSSndArcSymbol *symbol;
    struct NNSSndArcInfo *info;
    s32 loadBlockSize;
} NNSSndArc;

const NNSSndSeqParam *NNS_SndArcGetSeqParam(int seqNo);


void NNS_SndArcInit(NNSSndArc *arc, const char *filePath, NNSSndHeapHandle heap, BOOL symbolLoadFlag);


#define NNS_SND_ARC_LOAD_SEQ              (1 << 0)
#define NNS_SND_ARC_LOAD_BANK             (1 << 1)
#define NNS_SND_ARC_LOAD_WAVE             (1 << 2)
#define NNS_SND_ARC_LOAD_SEQARC           (1 << 3)
#define NNS_SND_ARC_LOAD_ALL               0xff

typedef struct NNSSndArcHeader {
    struct SNDBinaryFileHeader fileHeader;
    u32 symbolDataOffset;
    u32 symbolDataSize;
    u32 infoOffset;
    u32 infoSize;
    u32 fatOffset;
    u32 fatSize;
    u32 fileImageOffset;
    u32 fileImageSize;
} NNSSndArcHeader;

typedef struct NNSSndArc {
    NNSSndArcHeader header;
    BOOL file_open;
    struct NNSSndArcFat *fat;
    struct NNSSndArcSymbol *symbol;
    struct NNSSndArcInfo *info;
    s32 loadBlockSize;
} NNSSndArc;

typedef struct NNSSndArcBankInfo {
    u32 fileId;
    u16 waveArcNo[NNS_SND_ARC_BANK_TO_WAVEARC_NUM];
} NNSSndArcBankInfo;

const NNSSndArcBankInfo *NNS_SndArcGetBankInfo(int bankNo);
