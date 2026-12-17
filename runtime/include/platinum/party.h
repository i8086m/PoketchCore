#pragma once

#include "constants/heap.h"
#include "constants/pokemon.h"

#include "struct_defs/pokemon.h"

#include "savedata.h"

typedef struct Party {
    int capacity;
    int currentCount;
    Pokemon pokemon[MAX_PARTY_SIZE];
} Party;

Party *Party_New(enum HeapID heapID);

void Party_Init(Party *party);

void Party_InitWithCapacity(Party *party, int capacity);

int Party_GetCurrentCount(const Party *party);

Pokemon *Party_GetPokemonBySlotIndex(const Party *party, int slot);

Party *SaveData_GetParty(SaveData *saveData);
