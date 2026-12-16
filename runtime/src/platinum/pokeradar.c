#include "pokeradar.h"

#include "overlay006/radar_chain_records.h"

// Single use only, might remove later
void GetRadarMon(RadarChain *chain, int *species, int *level) {
    *species = 0;
    *level = 1;
}

#define RADAR_CHAIN_MOCK_VALUE 0

int GetChainCount(FieldSystem *fieldSystem) {
    return RADAR_CHAIN_MOCK_VALUE;
}

