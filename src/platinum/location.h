#pragma once


#include "platinum/enums/fieldmap.h"

enum FaceDirection {
    FACE_NONE = -1,
    FACE_UP = 0,
    FACE_DOWN,
    FACE_LEFT,
    FACE_RIGHT,
};

typedef struct Location {
    int x;
    int z;
} Location;
