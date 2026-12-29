#pragma once

#include "savedata.h"

// Dummy
typedef u32 Pokedex;

Pokedex *SaveData_GetPokedex(SaveData *saveData);

BOOL Pokedex_IsNationalDexObtained(const Pokedex *pokedex);

BOOL Pokedex_HasSeenSpecies(const Pokedex *pokedex, u16 species);
