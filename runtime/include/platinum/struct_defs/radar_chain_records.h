#pragma once

#define NUM_RADAR_RECORDS 3

typedef struct ChainRecord {
    u16 species;
    u16 chainCount;
} ChainRecord;

typedef struct RadarChainRecords {
    ChainRecord records[NUM_RADAR_RECORDS];
} RadarChainRecords;
