#pragma once

#include "struct_defs/daycare.h"

#include "savedata.h"


BOOL Daycare_HasEgg(const Daycare *daycare);

DaycareMon *Daycare_GetDaycareMon(Daycare *daycare, int slot);

BoxPokemon *DaycareMon_GetBoxMon(DaycareMon *daycareMon);

Daycare *SaveData_GetDaycare(SaveData *saveData);
