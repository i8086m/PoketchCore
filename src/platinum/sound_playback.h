#pragma once


void Sound_PlayEffect(uint16_t seqID);

void Sound_PlayPokemonCry(uint16_t species, uint8_t form);

void Sound_StopPokemonCries();

bool Sound_IsPokemonCryPlaying();
