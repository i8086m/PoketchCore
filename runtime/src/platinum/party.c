#include "party.h"

#include "enums/genders.h"
#include "pokemon.h"



int capacity;
int currentCount;
Pokemon pokemon[MAX_PARTY_SIZE];



static Party sParty = {
    .capacity = 6,
    .currentCount = 1,
    .pokemon[0] = {
        .box = {
            .species = SPECIES_PACHIRISU,
            .hasItem = FALSE,
            .friendship = MAX_FRIENDSHIP_VALUE,
            .isEgg = FALSE,
            .form = 0,
            .level = 50,
            .gender = GENDER_MALE,
        },
        .party = {
            .status = FALSE,
            .hp = 100,
            .maxHP = 100,
        }
    },
};

int Party_GetCurrentCount(const Party *party) {
    return party->currentCount;
}

Pokemon *Party_GetPokemonBySlotIndex(const Party *party, int slot) {
    return (Pokemon *) &party->pokemon[slot];
}

Party *SaveData_GetParty() {
    return &sParty;
}
