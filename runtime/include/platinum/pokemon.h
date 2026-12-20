#pragma once


#include "constants/species.h"
#include "constants/pokemon.h"
#include "constants/narc.h"

#include "struct_defs/pokemon.h"

#include "palette.h"


#define OTID_NOT_SET   0
#define OTID_SET       1
#define OTID_NOT_SHINY 2

#define FACE_BACK  0
#define FACE_FRONT 2

#define INIT_IVS_RANDOM 32

#define BATTLE_FRONTIER_BANLIST_SIZE 18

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


void Pokemon_Init(Pokemon *mon);

void BoxPokemon_Init(BoxPokemon *boxMon);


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

u32 SpeciesData_GetFormValue(int monSpecies, int monForm, enum SpeciesDataParam param);
