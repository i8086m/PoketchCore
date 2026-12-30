#pragma once

#include "field/field_system_decl.h"

#define NUM_RADAR_RECORDS 3


typedef struct ChainRecord {
    u16 species;
    u16 chainCount;
} ChainRecord;

typedef struct RadarChainRecords {
    ChainRecord records[NUM_RADAR_RECORDS];
} RadarChainRecords;


int RadarChainRecords_GetNumFilledSlots(FieldSystem *fieldSystem);

int RadarChainRecords_GetSpecies(FieldSystem *fieldSystem, u8 slot);

int RadarChainRecords_GetChainCount(FieldSystem *fieldSystem, u8 slot);

int RadarChainRecords_GetActiveChain(FieldSystem *fieldSystem);

int GetRadarSpecies(FieldSystem *fieldSystem);
