#pragma once


#include "platinum/enums/pokemon_data_params.h"
#include "platinum/enums/species.h"


#define MAX_SPECIES SPECIES_BAD_EGG
#define NATIONAL_DEX_COUNT (MAX_SPECIES - 2)

#define MAX_POKEMON_LEVEL 100

#define BASE_FRIENDSHIP_VALUE 70
#define MAX_FRIENDSHIP_VALUE  255

typedef struct BoxPokemon {
    uint16_t species;
    bool hasItem;
    uint8_t friendship;
    uint32_t isEgg: 1;
    uint32_t hasNickname: 1;
    uint8_t gender: 2;
    uint8_t form: 5;
    uint8_t level;
} BoxPokemon;

typedef struct PartyPokemon {
    uint32_t status;
    uint16_t hp;
    uint16_t maxHP;
} PartyPokemon;

typedef struct Pokemon {
    BoxPokemon box;
    PartyPokemon party;
} Pokemon;



uint32_t Pokemon_GetValue(Pokemon *mon, enum PokemonDataParam param, void *dest);

uint32_t BoxPokemon_GetValue(BoxPokemon *boxMon, enum PokemonDataParam param, void *dest);

BoxPokemon *Pokemon_GetBoxPokemon(Pokemon *mon);

uint8_t Pokemon_GetGender(Pokemon *mon);

uint8_t BoxPokemon_GetGender(BoxPokemon *boxMon);
