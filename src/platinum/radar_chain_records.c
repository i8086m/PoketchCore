#include "platinum/radar_chain_records.h"

#include "nitro/nitro.h"

#include "platinum/field/field_system.h"

#include "platinum/special_encounter.h"

static void SortChainRecords(RadarChainRecords *data, ChainRecord **sorted);

int RadarChainRecords_GetNumFilledSlots(FieldSystem *fieldSystem) {
    RadarChainRecords *recordsData = SpecialEncounter_GetRadarChainRecords(SaveData_GetSpecialEncounters());

    int filledSlots = 0;

    for (int i = 0; i < NUM_RADAR_RECORDS; i++) {
        if (recordsData->records[0].chainCount) {
            filledSlots++;
        }
    }

    return filledSlots;
}

int RadarChainRecords_GetSpecies(FieldSystem *fieldSystem, const uint8_t slot) {
    ChainRecord *records[NUM_RADAR_RECORDS];

    GF_ASSERT(slot < NUM_RADAR_RECORDS);

    RadarChainRecords *recordsData = SpecialEncounter_GetRadarChainRecords(SaveData_GetSpecialEncounters());
    SortChainRecords(recordsData, records);

    return records[slot]->species;
}

int RadarChainRecords_GetChainCount(FieldSystem *fieldSystem, const uint8_t slot) {
    ChainRecord *records[NUM_RADAR_RECORDS];

    GF_ASSERT(slot < NUM_RADAR_RECORDS);
    RadarChainRecords *recordsData = SpecialEncounter_GetRadarChainRecords(SaveData_GetSpecialEncounters());

    SortChainRecords(recordsData, records);
    return records[slot]->chainCount;
}

#define RADAR_CHAIN_COUNT_MOCK_VALUE 0

int RadarChainRecords_GetActiveChain(FieldSystem *fieldSystem) {
    return RADAR_CHAIN_COUNT_MOCK_VALUE;
}

int GetRadarSpecies(FieldSystem *fieldSystem) {
    return SPECIES_NONE;
}

// Sorts RadarChainRecords data in descending order.
static void SortChainRecords(RadarChainRecords *data, ChainRecord **sorted) {
    if (data->records[0].chainCount < data->records[1].chainCount) {
        if (data->records[1].chainCount < data->records[2].chainCount) {
            // 2 > 1 > 0
            sorted[0] = &data->records[2];
            sorted[1] = &data->records[1];
            sorted[2] = &data->records[0];
        } else if (data->records[0].chainCount < data->records[2].chainCount) {
            // 1 > 2 > 0
            sorted[0] = &data->records[1];
            sorted[1] = &data->records[2];
            sorted[2] = &data->records[0];
        } else {
            // 1 > 0 > 2
            sorted[0] = &data->records[1];
            sorted[1] = &data->records[0];
            sorted[2] = &data->records[2];
        }
    } else {
        if (data->records[0].chainCount < data->records[2].chainCount) {
            // 2 > 0 > 1
            sorted[0] = &data->records[2];
            sorted[1] = &data->records[0];
            sorted[2] = &data->records[1];
        } else if (data->records[1].chainCount < data->records[2].chainCount) {
            // 0 > 2 > 1
            sorted[0] = &data->records[0];
            sorted[1] = &data->records[2];
            sorted[2] = &data->records[1];
        } else {
            // 0 > 1 > 2
            sorted[0] = &data->records[0];
            sorted[1] = &data->records[1];
            sorted[2] = &data->records[2];
        }
    }
}
