#include "daycare_save.h"


#include "enums/genders.h"
#include "pokemon.h"


static Daycare sDaycare = {
    .mons[0] = {
        .boxMon = {
            .species = SPECIES_BULBASAUR,
            .hasItem = FALSE,
            .friendship = BASE_FRIENDSHIP_VALUE,
            .isEgg = FALSE,
            .form = 0,
            .level = 1,
            .gender = GENDER_MALE,
        },
        .steps = 0,
    },
    .mons[1] = {
        .boxMon = {
            .species = SPECIES_CHARMANDER,
            .hasItem = FALSE,
            .friendship = BASE_FRIENDSHIP_VALUE,
            .isEgg = FALSE,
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

BOOL Daycare_HasEgg(const Daycare *daycare) {
    return FALSE;
}

Daycare *SaveData_GetDaycare() {
    return &sDaycare;
}
