#ifndef POKEPLATINUM_DAYCARE_SAVE_H
#define POKEPLATINUM_DAYCARE_SAVE_H

#include "struct_defs/daycare.h"

#include "pokemon.h"
#include "savedata.h"


BOOL Daycare_HasEgg(const Daycare *daycare);

DaycareMon *Daycare_GetDaycareMon(Daycare *daycare, int slot);

BoxPokemon *DaycareMon_GetBoxMon(DaycareMon *daycareMon);

Daycare *SaveData_GetDaycare(SaveData *saveData);

#endif // POKEPLATINUM_DAYCARE_SAVE_H
