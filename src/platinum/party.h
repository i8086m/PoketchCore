#pragma once

#include "platinum/pokemon.h"

#define MAX_PARTY_SIZE  6



typedef struct Party {
    int capacity;
    int currentCount;
    Pokemon pokemon[MAX_PARTY_SIZE];
} Party;

int Party_GetCurrentCount(const Party *party);

Pokemon *Party_GetPokemonBySlotIndex(const Party *party, int slot);

Party *SaveData_GetParty();
