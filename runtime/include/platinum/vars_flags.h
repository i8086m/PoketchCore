#pragma once

#include "savedata.h"


#define NUM_VARS 0
#define NUM_FLAGS 0

typedef struct VarsFlags {
    u16 vars[NUM_VARS];
    u8 flags[NUM_FLAGS / 8];
} VarsFlags;

VarsFlags *SaveData_GetVarsFlags(SaveData *saveData);
