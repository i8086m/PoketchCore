#pragma once

#include "platinum/daycare.h"



bool Daycare_HasEgg(const Daycare *daycare);

DaycareMon *Daycare_GetDaycareMon(Daycare *daycare, int slot);

BoxPokemon *DaycareMon_GetBoxMon(DaycareMon *daycareMon);

Daycare *SaveData_GetDaycare();
