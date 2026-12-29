#include "daycare_save.h"


#include "genders.h"
#include "item.h"
#include "pokemon.h"
#include "savedata.h"


static Daycare sDaycare = {
    .mons[0] = {
        .boxMon = {
            .species = SPECIES_BULBASAUR,
            .heldItem = ITEM_NONE,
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
            .heldItem = ITEM_NONE,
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

Daycare *SaveData_GetDaycare(SaveData *saveData) {
    return &sDaycare;
}
