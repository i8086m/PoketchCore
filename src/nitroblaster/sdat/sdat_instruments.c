#include "nitroblaster/sdat/sdat_instruments.h"
#include "nitroblaster/sdat/sdat_waves.h"

// PSG
static const SoundInstrument BANK750_INST87 = {
    .waveID = 3, .baseNote = 60, .attack = 125, .decay = 90, .sustain = 0, .release = 127, .pan = 64, .type = NoteType_PSG_SQUARE_WAVE
};

// PSG
static const SoundInstrument BANK750_INST98 = {
    .waveID = 3, .baseNote = 60, .attack = 126, .decay = 100, .sustain = 40, .release = 127, .pan = 64, .type = NoteType_PSG_SQUARE_WAVE
};

// PSG
static const SoundInstrument BANK750_INST126 = {
    .waveID = 0, .baseNote = 60, .attack = 118, .decay = 120, .sustain = 0, .release = 115, .pan = 64, .type = NoteType_PSG_WHITE_NOISE
};

// PCM
static const SoundInstrument BANK750_INST102 = {
    .waveID = SfxWave5, .baseNote = 60, .attack = 125, .decay = 127, .sustain = 127, .release = 127, .pan = 64, .type = NoteType_PCM
};

// PCM
static const SoundInstrument BANK750_INST103 = {
    .waveID = SfxWave0, .baseNote = 24, .attack = 127, .decay = 127, .sustain = 127, .release = 127, .pan = 64, .type = NoteType_PCM
};

const SoundInstrument *SDAT_GetPoketchInstrument(uint32_t instID) {
    switch (instID) {
        case 87: return &BANK750_INST87;
        case 98: return &BANK750_INST98;
        case 102: return &BANK750_INST102;
        case 103: return &BANK750_INST103;
        case 126: return &BANK750_INST126;
        default: return nullptr;
    }
}
