#pragma once

#include "../struct_defs/daycare.h"

#include "../party.h"

u8 Daycare_CountMons(Daycare *daycare);

int DaycareMon_GiveExperience(DaycareMon *daycareMon);

u32 BoxMon_GetPairDaycareCompatibilityLevel(BoxPokemon **boxMonPair);
