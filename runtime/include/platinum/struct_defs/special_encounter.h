#pragma once

#include "generated/roaming_slots.h"

#include "struct_defs/radar_chain_records.h"

#include "field/field_system.h"

#define FLUTE_FACTOR_NONE       0
#define FLUTE_FACTOR_USED_BLACK 1 // decreases encounter rate by 50%
#define FLUTE_FACTOR_USED_WHITE 2 // increases encounter rate by 50%

typedef struct Roamer {
    int currentMapId;
    u32 ivs;
    u32 personality;
    u16 species;
    u16 currentHP;
    u8 level;
    u8 status;
    u8 active;
} Roamer;


typedef struct SpecialEncounter {
    RadarChainRecords chainRecords;
    Roamer roamers[ROAMING_SLOT_MAX];
} SpecialEncounter;
