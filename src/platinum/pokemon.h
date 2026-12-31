#pragma once


#include "platinum/enums/pokemon_data_params.h"
#include "platinum/enums/species.h"
#include "platinum/narc.h"

#define MAX_SPECIES        SPECIES_BAD_EGG
#define NATIONAL_DEX_COUNT (MAX_SPECIES - 2)

#define MAX_POKEMON_LEVEL 100

#define BASE_FRIENDSHIP_VALUE 70
#define MAX_FRIENDSHIP_VALUE  255
#define LOW_FRIENDSHIP_LIMIT  100
#define MED_FRIENDSHIP_LIMIT  200
#define HIGH_FRIENDSHIP_LIMIT MAX_FRIENDSHIP_VALUE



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


uint32_t Pokemon_GetValue(Pokemon *mon, enum PokemonDataParam param, void *dest);

uint32_t BoxPokemon_GetValue(BoxPokemon *boxMon, enum PokemonDataParam param, void *dest);

BoxPokemon *Pokemon_GetBoxPokemon(Pokemon *mon);

uint16_t Pokemon_NationalDexNumber(uint16_t sinnohDexNumber);

bool BoxPokemon_EnterDecryptionContext(BoxPokemon *boxMon);

bool BoxPokemon_ExitDecryptionContext(BoxPokemon *boxMon, bool reencrypt);

bool Pokemon_EnterDecryptionContext(Pokemon *boxMon);

bool Pokemon_ExitDecryptionContext(Pokemon *boxMon, bool reencrypt);

uint8_t Pokemon_GetGender(Pokemon *mon);

uint8_t BoxPokemon_GetGender(BoxPokemon *boxMon);
