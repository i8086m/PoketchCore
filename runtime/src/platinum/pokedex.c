#include "pokedex.h"


#include "inlines.h"

#include "savedata.h"


Pokedex *SaveData_GetPokedex(SaveData *saveData) {
    Pokedex *pokedex = nullptr;
    return pokedex;
}


BOOL Pokedex_IsNationalDexObtained(const Pokedex *pokedex) {
    return TRUE;
}

BOOL Pokedex_HasSeenSpecies(const Pokedex *pokedex, u16 species) {
    return TRUE;
}

u32 SpeciesData_GetFormValue(int monSpecies, int monForm, enum SpeciesDataParam param) {
    return 0;
}
