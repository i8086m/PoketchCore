#pragma once


#include "res/sound/pl_sound_data.naix"

enum BGMFadeInType {
    BGM_FADE_IN_TYPE_FROM_ZERO = 0, // Fade in from volume 0
    BGM_FADE_IN_TYPE_FROM_CURRENT = 1, // Fade in from the current volume
};

void Sound_PlayEffect(uint16_t seqID);

void Sound_PlayPokemonCry(uint16_t species, uint8_t form);

void Sound_StopPokemonCries();

BOOL Sound_IsPokemonCryPlaying();
