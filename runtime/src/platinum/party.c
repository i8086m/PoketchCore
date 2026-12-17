#include "party.h"

#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "pokemon.h"
#include "savedata.h"


Party *Party_New(enum HeapID heapID) {
    Party *party = Heap_Alloc(heapID, sizeof(Party));
    Party_Init(party);

    return party;
}

void Party_Init(Party *party) {
    Party_InitWithCapacity(party, MAX_PARTY_SIZE);
}

void Party_InitWithCapacity(Party *party, int capacity) {
    int i;

    GF_ASSERT(capacity <= MAX_PARTY_SIZE);
    memset(party, 0, sizeof(Party));

    party->currentCount = 0;
    party->capacity = capacity;

    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        Pokemon_Init(&party->pokemon[i]);
    }
}

int Party_GetCurrentCount(const Party *party) {
    return party->currentCount;
}

Pokemon *Party_GetPokemonBySlotIndex(const Party *party, int slot) {
    return (Pokemon *) &party->pokemon[slot];
}

Party *SaveData_GetParty(SaveData *saveData) {
    Party *party = nullptr;
    return party;
}
