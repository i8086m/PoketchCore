#pragma once


typedef enum SoundNoteType {
    NoteType_PCM,
    NoteType_PSG_SQUARE_WAVE,
    NoteType_PSG_WHITE_NOISE,
} SoundNoteType;


// This struct represets SingleNoteInstrument which this only type used by the poketch
typedef struct SoundInstrument {
    uint16_t waveID; // PCM: SWAV index / PSG: duty cycle (0..7)
    uint8_t baseNote; // Root MIDI note
    uint8_t pan; // Stereo pan (0..127, Centered at 64)
    SoundNoteType type;
    // Envelope settings
    uint8_t attack; // Attack rate (0..127)
    uint8_t decay; // Decay rate (0..127)
    uint8_t sustain; // Sustain level (0..127)
    uint8_t release; // Release rate (0..127)
} SoundInstrument;

const SoundInstrument *SDAT_GetPoketchInstrument(uint32_t instID);
