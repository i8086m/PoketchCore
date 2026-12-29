#pragma once



typedef struct BoxPokemon {
    u16 species;
    u16 heldItem;
    u8 friendship;
    u32 isEgg: 1;
    u32 hasNickname: 1;
    u8 gender: 2;
    u8 form: 5;
    u8 level;
} BoxPokemon;

typedef struct PartyPokemon {
    u32 status;
    u16 hp;
    u16 maxHP;
} PartyPokemon;

typedef struct Pokemon {
    BoxPokemon box;
    PartyPokemon party;
} Pokemon;
