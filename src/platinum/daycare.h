#pragma once

#include "platinum/party.h"

#define NUM_DAYCARE_MONS  2


// Parent compatibility scores
#define PARENTS_INCOMPATIBLE 3
#define PARENTS_LOW_COMPATIBILITY 2
#define PARENTS_MED_COMPATIBILITY 1
#define PARENTS_MAX_COMPATIBILITY 0


typedef struct DaycareMon {
    BoxPokemon boxMon;
    uint32_t steps;
} DaycareMon;

typedef struct Daycare {
    DaycareMon mons[NUM_DAYCARE_MONS];
    uint8_t stepCounter;
} Daycare;

uint8_t Daycare_CountMons(Daycare *daycare);

int DaycareMon_GiveExperience(DaycareMon *daycareMon);

uint32_t BoxMon_GetPairDaycareCompatibilityLevel(BoxPokemon **boxMonPair);
