#include "pokeradar.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"

#include "struct_defs/radar_chain_records.h"

#include "field/field_system.h"

#include "overlay006/radar_chain_records.h"


#include "field_task.h"

#include "heap.h"
#include "inlines.h"

#include "overworld_anim_manager.h"

#include "sound_playback.h"
#include "special_encounter.h"

typedef struct {
    int x;
    int z;
    int shakeType;
    BOOL active;
    BOOL continueChain;
    BOOL shiny;
    OverworldAnimManager *unk_18;
    VecFx32 position;
} GrassPatch;

typedef struct RadarChain {
    int shakeType;
    int count;
    int species;
    int level;
    BOOL active;
    BOOL unk_14;
    BOOL unk_18;
    GrassPatch patch[NUM_GRASS_PATCHES];
    u8 unk_D0;
} RadarChain;

static BOOL CheckTileIsGrass(FieldSystem *fieldSystem, const fx32 param1, const int param2, const int param3, const u8 param4, const u8 param5,
                             GrassPatch *patch);

static BOOL PlayerStandingInPatch(const RadarChain *chain, const int x, const int z, u8 *patchMatch);

static void TryReplaceLowestChainRecord(FieldSystem *fieldSystem, RadarChain *chain);

static u8 GetLowestChainRecordSlot(FieldSystem *fieldSystem);

static BOOL CheckPatchContinueChain(const u8 patchRing, const int battleResult);

static BOOL CheckPatchShiny(const int param0);

static void IncWithCap(int *param0);


void RadarChain_Free(RadarChain *chain) {
    Heap_Free(chain);
}

void RadarChain_Clear(RadarChain *chain) {
    chain->count = 0;
    chain->shakeType = PATCH_SHAKE_SOFT;
    chain->species = 0;
    chain->level = 0;
    chain->active = FALSE;
    chain->unk_D0 = 0;
    chain->unk_14 = 1;
    chain->unk_18 = 0;
    MI_CpuClear8(chain->patch, sizeof(GrassPatch) * NUM_GRASS_PATCHES);
    for (u8 patchRing = 0; patchRing < NUM_GRASS_PATCHES; patchRing++) {
        chain->patch[patchRing].active = FALSE;
    }
}


void SetupGrassPatches(FieldSystem *fieldSystem, const int param1, RadarChain *chain) {
    for (u8 patchRing = 0; patchRing < NUM_GRASS_PATCHES; patchRing++) {
        if (chain->patch[patchRing].active) {
            chain->patch[patchRing].continueChain = CheckPatchContinueChain(patchRing, param1);
            if (!chain->patch[patchRing].continueChain) {
                if (LCRNG_RandMod(100) < 50) {
                    // If the patch will break the chain, it has a 50/50 chance of shaking the other type
                    chain->patch[patchRing].shakeType = PATCH_SHAKE_SOFT;
                } else {
                    chain->patch[patchRing].shakeType = PATCH_SHAKE_HARD;
                }
                chain->patch[patchRing].shiny = FALSE;
            } else {
                chain->patch[patchRing].shakeType = chain->shakeType;
                // A patch that continues the chain, shakes the type the chain is set to
                chain->patch[patchRing].shiny = CheckPatchShiny(fieldSystem->chain->count);
            }
        }
    }
}


BOOL PokeRadar_ShouldDoRadarEncounter(const int playerX, const int playerZ, FieldSystem *fieldSystem, RadarChain *chain, int *shake, BOOL *preserveChain,
                                      BOOL *isShiny) {
    u8 patchRing;
    *preserveChain = 0;
    *isShiny = 0;

    if (!PlayerStandingInPatch(chain, playerX, playerZ, &patchRing)) {
        return FALSE;
    }

    chain->unk_18 = 1;
    BOOL continueChain = chain->patch[patchRing].continueChain;
    int shakeType = chain->patch[patchRing].shakeType;

    if (chain->unk_14 == 0) {
        if (continueChain) {
            IncWithCap(&(chain->count));
            *shake = shakeType;
            *preserveChain = 1;
            TryReplaceLowestChainRecord(fieldSystem, chain);
            *isShiny = chain->patch[patchRing].shiny;
            return TRUE;
        } else {
            *shake = shakeType;
        }
    } else {
        *shake = shakeType;
        chain->unk_14 = 0;
        chain->unk_D0 = GetLowestChainRecordSlot(fieldSystem);
    }

    chain->shakeType = *shake;
    return TRUE;
}

void SetRadarMon(RadarChain *chain, const int species, const int level) {
    GF_ASSERT(species != 0);
    chain->species = species;
    chain->level = level;
}

void GetRadarMon(RadarChain *chain, int *species, int *level) {
    *species = chain->species;
    *level = chain->level;
}

const BOOL sub_02069798(const RadarChain *chain) {
    return chain->unk_18;
}

BOOL GetRadarChainActive(const RadarChain *chain) {
    return chain->active;
}

// Checks if the player is standing in any of the shaking patches.
static BOOL PlayerStandingInPatch(const RadarChain *chain, const int x, const int z, u8 *patchMatch) {
    for (u8 patchRing = 0; patchRing < NUM_GRASS_PATCHES; patchRing++) {
        if (chain->patch[patchRing].active) {
            if ((chain->patch[patchRing].x == x) && (chain->patch[patchRing].z == z)) {
                *patchMatch = patchRing;
                return TRUE;
            }
        }
    }
    return FALSE;
}

static void TryReplaceLowestChainRecord(FieldSystem *fieldSystem, RadarChain *chain) {
    RadarChainRecords *chainRecordData = SpecialEncounter_GetRadarChainRecords(SaveData_GetSpecialEncounters(fieldSystem->saveData));
    int lowestRecord = chainRecordData->records[chain->unk_D0].chainCount;

    if (lowestRecord < chain->count) {
        chainRecordData->records[chain->unk_D0].chainCount = chain->count;
        chainRecordData->records[chain->unk_D0].species = chain->species;
        RadarChainRecords_SortSavedRecords(chainRecordData);
        if (chainRecordData->records[chain->unk_D0].chainCount <= chain->count) {
            for (int v2 = 0; v2 < NUM_RADAR_RECORDS; v2++) {
                if (chainRecordData->records[((NUM_RADAR_RECORDS - 1) - v2)].chainCount == chain->count) {
                    chain->unk_D0 = ((NUM_RADAR_RECORDS - 1) - v2);
                    return;
                }
            }
            GF_ASSERT(FALSE);
        }
    }
}

// Returns the index of the record with the lowest chain, or the first empty slot if there is one.
static u8 GetLowestChainRecordSlot(FieldSystem *fieldSystem) {
    u8 slotToReplace;
    BOOL lowerChain;
    RadarChainRecords *recordsData = SpecialEncounter_GetRadarChainRecords(SaveData_GetSpecialEncounters(fieldSystem->saveData));

    for (slotToReplace = 0; slotToReplace < NUM_RADAR_RECORDS; slotToReplace++) {
        if (recordsData->records[slotToReplace].species == 0) {
            return slotToReplace;
        }
    }

    lowerChain = recordsData->records[0].chainCount < recordsData->records[1].chainCount ? 1 : 0;
    if (lowerChain) {
        slotToReplace = 0;
    } else {
        slotToReplace = 1;
    }

    lowerChain = recordsData->records[slotToReplace].chainCount < recordsData->records[2].chainCount ? 1 : 0;
    if (!lowerChain) {
        slotToReplace = 2;
    }

    return slotToReplace;
}

static BOOL CheckPatchContinueChain(const u8 patchRing, const int battleResult) {
    u8 *rates;
    u8 ratesNormal[4] = {88, 68, 48, 28};
    u8 ratesBoosted[4] = {98, 78, 58, 38};

    if (battleResult == BATTLE_RESULT_WIN) {
        // If the battle resulted in fainting the mon, use the regular rates
        rates = ratesNormal;
    } else if (battleResult == BATTLE_RESULT_CAPTURED_MON) {
        // If the battle resulted in a capture, use the boosted rates
        rates = ratesBoosted;
    }

    if (LCRNG_RandMod(100) < rates[patchRing]) {
        // Check if random number falls within the rates
        return TRUE; // Patch will continue the chain
    } else {
        return FALSE; // Patch will break the chain
    }
}


static BOOL CheckPatchShiny(const int chainCount) {
    if (!chainCount) {
        return FALSE;
    }

    int rate = 8200 - (chainCount * 200);
    if (rate < 200) {
        rate = 200;
    }

    if (!LCRNG_RandMod(rate)) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void RadarChain_Increment(FieldSystem *fieldSystem) {
    IncWithCap(&(fieldSystem->chain->count));
    TryReplaceLowestChainRecord(fieldSystem, fieldSystem->chain);
}

int GetChainCount(FieldSystem *fieldSystem) {
    return fieldSystem->chain->count;
}


static void IncWithCap(int *param0) {
    (*param0)++;
    if ((*param0) > 999) {
        (*param0) = 999;
    }
}
