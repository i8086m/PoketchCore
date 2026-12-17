#include "party.h"
#include "pokemon.h"
#include "savedata.h"


int Party_GetCurrentCount(const Party *party) {
    return party->currentCount;
}

Pokemon *Party_GetPokemonBySlotIndex(const Party *party, int slot) {
    return (Pokemon *) &party->pokemon[slot];
}

Party *SaveData_GetParty(SaveData *saveData) {
    static Party party =  {
        .capacity = 6,
        .currentCount = 0
    };

    static bool pokemonInitialized = false;

    if (!pokemonInitialized) {
        for (int i = 0; i < MAX_PARTY_SIZE; i++) {
            Pokemon_Init(&party.pokemon[i]);
        }
        pokemonInitialized = true;
    }

    return &party;
}
