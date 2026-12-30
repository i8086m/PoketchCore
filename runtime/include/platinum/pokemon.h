#pragma once


#include "enums/pokemon_data_params.h"
#include "enums/species.h"
#include "narc.h"

#define MAX_SPECIES        SPECIES_BAD_EGG
#define NATIONAL_DEX_COUNT (MAX_SPECIES - 2)

#define MAX_POKEMON_LEVEL 100

#define BASE_FRIENDSHIP_VALUE 70
#define MAX_FRIENDSHIP_VALUE  255
#define LOW_FRIENDSHIP_LIMIT  100
#define MED_FRIENDSHIP_LIMIT  200
#define HIGH_FRIENDSHIP_LIMIT MAX_FRIENDSHIP_VALUE



typedef struct BoxPokemon {
    u16 species;
    BOOL hasItem;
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




enum FriendshipEvents {
    FRIENDSHIP_EVENT_LEVEL_UP,
    FRIENDSHIP_EVENT_UNK_1,
    FRIENDSHIP_EVENT_UNK_2,
    FRIENDSHIP_EVENT_BEAT_GYM_LEADER_E4_OR_CHAMPION,
    FRIENDSHIP_EVENT_LEARN_TMHM,
    FRIENDSHIP_EVENT_WALK_CYCLE,
    FRIENDSHIP_EVENT_BATTLE_FAINT,
    FRIENDSHIP_EVENT_POISON_SURVIVE,
    FRIENDSHIP_EVENT_BATTLE_FAINT_HIGH_LVL_DIFF,
    FRIENDSHIP_EVENT_CONTEST_WIN,
    FRIENDSHIP_EVENT_MAX
};

enum EvolutionClass {
    EVO_CLASS_BY_LEVEL = 0,
    EVO_CLASS_BY_TRADE,
    EVO_CLASS_UNUSED_02,
    EVO_CLASS_BY_ITEM,
};

typedef struct TrainerClassGraphicIndex {
    enum NarcID narcID;
    int tiles;
    int palette;
    int cells;
    int anims;
    int scan;
} TrainerClassGraphicIndex;


u32 Pokemon_GetValue(Pokemon *mon, enum PokemonDataParam param, void *dest);

u32 BoxPokemon_GetValue(BoxPokemon *boxMon, enum PokemonDataParam param, void *dest);

BoxPokemon *Pokemon_GetBoxPokemon(Pokemon *mon);

u16 Pokemon_NationalDexNumber(u16 sinnohDexNumber);

BOOL BoxPokemon_EnterDecryptionContext(BoxPokemon *boxMon);

BOOL BoxPokemon_ExitDecryptionContext(BoxPokemon *boxMon, BOOL reencrypt);

BOOL Pokemon_EnterDecryptionContext(Pokemon *boxMon);

BOOL Pokemon_ExitDecryptionContext(Pokemon *boxMon, BOOL reencrypt);

u8 Pokemon_GetGender(Pokemon *mon);

u8 BoxPokemon_GetGender(BoxPokemon *boxMon);
