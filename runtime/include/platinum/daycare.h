#pragma once

#include "party.h"

#define NUM_DAYCARE_MONS  2


// Parent compatibility scores
#define PARENTS_INCOMPATIBLE 3
#define PARENTS_LOW_COMPATIBILITY 2
#define PARENTS_MED_COMPATIBILITY 1
#define PARENTS_MAX_COMPATIBILITY 0


typedef struct DaycareMon {
    BoxPokemon boxMon;
    u32 steps;
} DaycareMon;

typedef struct Daycare {
    DaycareMon mons[NUM_DAYCARE_MONS];
    u8 stepCounter;
} Daycare;

u8 Daycare_CountMons(Daycare *daycare);

int DaycareMon_GiveExperience(DaycareMon *daycareMon);

u32 BoxMon_GetPairDaycareCompatibilityLevel(BoxPokemon **boxMonPair);
