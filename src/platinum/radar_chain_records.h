#pragma once


#define NUM_RADAR_RECORDS 3


typedef struct ChainRecord {
    uint16_t species;
    uint16_t chainCount;
} ChainRecord;

typedef struct RadarChainRecords {
    ChainRecord records[NUM_RADAR_RECORDS];
} RadarChainRecords;


int RadarChainRecords_GetNumFilledSlots();

int RadarChainRecords_GetSpecies(uint8_t slot);

int RadarChainRecords_GetChainCount(uint8_t slot);

int RadarChainRecords_GetActiveChain();

int GetRadarSpecies();
