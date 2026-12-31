#include "platinum/daycare_save.h"


#include "platinum/enums/genders.h"
#include "platinum/pokemon.h"


static Daycare sDaycare = {
    .mons[0] = {
        .boxMon = {
            .species = SPECIES_BULBASAUR,
            .hasItem = false,
            .friendship = BASE_FRIENDSHIP_VALUE,
            .isEgg = false,
            .form = 0,
            .level = 1,
            .gender = GENDER_MALE,
        },
        .steps = 0,
    },
    .mons[1] = {
        .boxMon = {
            .species = SPECIES_CHARMANDER,
            .hasItem = false,
            .friendship = BASE_FRIENDSHIP_VALUE,
            .isEgg = false,
            .form = 0,
            .level = 1,
            .gender = GENDER_MALE,
        },
        .steps = 0,
    },
    .stepCounter = 0,
};



DaycareMon *Daycare_GetDaycareMon(Daycare *daycare, int slot) {
    return &daycare->mons[slot];
}

BoxPokemon *DaycareMon_GetBoxMon(DaycareMon *daycareMon) {
    return &daycareMon->boxMon;
}

bool Daycare_HasEgg(const Daycare *daycare) {
    return false;
}

Daycare *SaveData_GetDaycare() {
    return &sDaycare;
}
