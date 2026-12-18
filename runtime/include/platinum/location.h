#pragma once

#include "map_header.h"
#include "savedata.h"

enum FaceDirection {
    FACE_NONE = -1,
    FACE_UP = 0,
    FACE_DOWN,
    FACE_LEFT,
    FACE_RIGHT,
};

typedef struct Location {
    MapHeaderID mapHeaderID;
    int x;
    int z;
} Location;
