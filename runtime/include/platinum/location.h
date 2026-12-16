#pragma once

#include "constants/fieldmap.h"

#include "savedata.h"

#define WARP_ID_NONE    -1
#define WARP_ID_DYNAMIC 256

enum FaceDirection {
    FACE_NONE = -1,
    FACE_UP = 0,
    FACE_DOWN,
    FACE_LEFT,
    FACE_RIGHT,
};

typedef struct Location {
    enum MapHeaderID mapHeaderID;
    int warpId;
    int x;
    int z;
    int faceDirection;
} Location;

void Location_Set(Location *location, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int faceDirection);

void SetPlayerStartLocation(Location *outLocation);

void SetPlayerFirstRespawnLocation(Location *outLocation);

void InitPlayerStartLocation(SaveData *saveData);
