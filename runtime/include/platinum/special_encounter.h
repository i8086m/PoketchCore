#pragma once

#include "radar_chain_records.h"
#include "enums/roaming_slots.h"


// for SpecialEncounter_GetDailyMon
#define DAILY_MARSH 1
#define DAILY_SWARM 2

#define NUM_TROPHY_GARDEN_SPECIAL_MONS 16
#define TROPHY_GARDEN_SLOT_NONE        0xFFFF

// for Roamer_Get/SetData
#define ROAMER_DATA_MAP_ID      1
#define ROAMER_DATA_IVS         2
#define ROAMER_DATA_PERSONALITY 3
#define ROAMER_DATA_SPECIES     4
#define ROAMER_DATA_CURRENT_HP  5
#define ROAMER_DATA_LEVEL       6
#define ROAMER_DATA_STATUS      7
#define ROAMER_DATA_ACTIVE      8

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


RadarChainRecords *SpecialEncounter_GetRadarChainRecords(SpecialEncounter *speEnc);

SpecialEncounter *SaveData_GetSpecialEncounters();

Roamer *SpecialEncounter_GetRoamer(SpecialEncounter *speEnc, u8 slot);

u32 Roamer_GetData(const Roamer *roamer, u8 dataType);
