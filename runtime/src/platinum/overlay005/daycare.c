#include "overlay005/daycare.h"

#include "daycare_save.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"

u32 BoxMon_GetPairDaycareCompatibilityLevel(BoxPokemon **boxMonPair) {
    return 0;
}

u8 Daycare_CountMons(Daycare *daycare) {
    u8 count = 0;

    for (int i = 0; i < 2; i++) {
        DaycareMon *daycareMon = Daycare_GetDaycareMon(daycare, i);
        BoxPokemon *boxMon = DaycareMon_GetBoxMon(daycareMon);

        if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) != SPECIES_NONE) {
            count++;
        }
    }

    return count;
}

int DaycareMon_GiveExperience(DaycareMon *daycareMon) {
    return 1;
}
