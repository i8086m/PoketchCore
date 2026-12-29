#include "overlay005/daycare.h"

#include "daycare_save.h"
#include "genders.h"
#include "item.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"



u32 BoxMon_GetPairDaycareCompatibilityLevel(BoxPokemon **boxMonPair) {
    // Hardcoded, sorry! Too much dependencies needed for a complete implementation
    return PARENTS_MED_COMPATIBILITY;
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
    return daycareMon->boxMon.level;
}
