#pragma once

#include "platinum/field/field_system_decl.h"

#define NUM_RADAR_RECORDS 3


typedef struct ChainRecord {
    uint16_t species;
    uint16_t chainCount;
} ChainRecord;

typedef struct RadarChainRecords {
    ChainRecord records[NUM_RADAR_RECORDS];
} RadarChainRecords;


int RadarChainRecords_GetNumFilledSlots(FieldSystem *fieldSystem);

int RadarChainRecords_GetSpecies(FieldSystem *fieldSystem, uint8_t slot);

int RadarChainRecords_GetChainCount(FieldSystem *fieldSystem, uint8_t slot);

int RadarChainRecords_GetActiveChain(FieldSystem *fieldSystem);

int GetRadarSpecies(FieldSystem *fieldSystem);
