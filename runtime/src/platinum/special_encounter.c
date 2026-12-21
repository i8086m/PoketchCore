#include "special_encounter.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/radar_chain_records.h"
#include "struct_defs/special_encounter.h"

#include "math_util.h"
#include "roaming_pokemon.h"
#include "savedata.h"


RadarChainRecords *SpecialEncounter_GetRadarChainRecords(SpecialEncounter *speEnc) {
    return &(speEnc->chainRecords);
}

SpecialEncounter *SaveData_GetSpecialEncounters(SaveData *saveData) {
    static SpecialEncounter enc = {
        .chainRecords = {},
        .roamers = {{.currentMapId = MAP_345, .species = SPECIES_MESPRIT, .currentHP = 155, .level = 50, .status = 0, .active = 1,}, {}, {}, {}, {}, {},},
    };
    return &enc;
}

Roamer *SpecialEncounter_GetRoamer(SpecialEncounter *speEnc, const u8 slot) {
    GF_ASSERT(slot < ROAMING_SLOT_MAX);
    return &(speEnc->roamers[slot]);
}

u32 Roamer_GetData(const Roamer *roamer, const u8 dataType) {
    u32 data; // awesome uninitialized variable with no default case

    switch (dataType) {
        case ROAMER_DATA_MAP_ID:
            data = roamer->currentMapId;
            break;
        case ROAMER_DATA_IVS:
            data = roamer->ivs;
            break;
        case ROAMER_DATA_PERSONALITY:
            data = roamer->personality;
            break;
        case ROAMER_DATA_SPECIES:
            data = roamer->species;
            break;
        case ROAMER_DATA_CURRENT_HP:
            data = roamer->currentHP;
            break;
        case ROAMER_DATA_LEVEL:
            data = roamer->level;
            break;
        case ROAMER_DATA_STATUS:
            data = roamer->status;
            break;
        case ROAMER_DATA_ACTIVE:
            data = roamer->active;
            break;
    }

    return data;
}
