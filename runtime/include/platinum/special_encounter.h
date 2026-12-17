#pragma once

#include "struct_defs/radar_chain_records.h"
#include "struct_defs/special_encounter.h"

#include "savedata.h"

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

RadarChainRecords *SpecialEncounter_GetRadarChainRecords(SpecialEncounter *speEnc);

SpecialEncounter *SaveData_GetSpecialEncounters(SaveData *saveData);

Roamer *SpecialEncounter_GetRoamer(SpecialEncounter *speEnc, const u8 slot);

u32 Roamer_GetData(const Roamer *roamer, const u8 dataType);
