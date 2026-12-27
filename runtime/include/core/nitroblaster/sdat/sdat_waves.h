
#pragma once

typedef enum SWaveType {
    WaveTypeADPCM,
} SWaveType;

typedef struct SWave {
    SWaveType type;
    bool isLooped;
    uint32_t sampleRate;
    uint32_t time;
    uint32_t loopOffset;
    uint32_t totalLength;
    const uint32_t *rawWaveData;
} SWave;

const SWave *SDAT_GetPoketchSWave(uint32_t soundID);
