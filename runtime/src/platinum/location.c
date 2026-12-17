#include "location.h"

#include "constants/fieldmap.h"

#include "savedata.h"

static const Location sPlayerStartLocation = {
    .mapHeaderID = MAP_HEADER_TWINLEAF_TOWN_PLAYER_HOUSE_2F, .warpId = WARP_ID_NONE, .x = 4, .z = 6, .faceDirection = FACE_UP,
};

static const Location sPlayerFirstRespawnLocation = {
    .mapHeaderID = MAP_HEADER_TWINLEAF_TOWN, .warpId = WARP_ID_NONE, .x = 116, .z = 886, .faceDirection = FACE_DOWN,
};

void SetPlayerStartLocation(Location *outLocation) {
    *outLocation = sPlayerStartLocation;
}

void SetPlayerFirstRespawnLocation(Location *outLocation) {
    *outLocation = sPlayerFirstRespawnLocation;
}

void InitPlayerStartLocation(SaveData *saveData) {
}

void Location_Set(Location *location, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int faceDirection) {
    location->mapHeaderID = mapHeaderID;
    location->warpId = warpId;
    location->x = x;
    location->z = z;
    location->faceDirection = faceDirection;
}
