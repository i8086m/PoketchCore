#pragma once

typedef enum SfxWaves {
    SfxWave0,
    SfxWave5,
} SfxWaves;

typedef struct SWave {
    bool isLooped;
    uint32_t sampleRate;
    uint16_t count;
    uint16_t loop;
    const int16_t *pcmData;
} SWave;

const SWave *SDAT_GetPoketchSWave(uint32_t soundID);
