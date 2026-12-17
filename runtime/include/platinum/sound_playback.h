#pragma once


#include "res/sound/pl_sound_data.naix"

enum BGMFadeInType {
    BGM_FADE_IN_TYPE_FROM_ZERO = 0, // Fade in from volume 0
    BGM_FADE_IN_TYPE_FROM_CURRENT = 1, // Fade in from the current volume
};

BOOL Sound_PlayEffect(u16 seqID);

BOOL Sound_PlayPokemonCry(u16 species, u8 form);

void Sound_StopPokemonCries();

BOOL Sound_IsPokemonCryPlaying();

void Sound_ClearPokemonCryParams();
