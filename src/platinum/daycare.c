#include "platinum/daycare.h"

#include "platinum/daycare_save.h"
#include "platinum/pokemon.h"


uint32_t BoxMon_GetPairDaycareCompatibilityLevel(BoxPokemon **boxMonPair) {
    // Hardcoded, sorry! Too much dependencies needed for a complete implementation
    return PARENTS_MED_COMPATIBILITY;
}

uint8_t Daycare_CountMons(Daycare *daycare) {
    uint8_t count = 0;

    for (int i = 0; i < 2; i++) {
        DaycareMon *daycareMon = Daycare_GetDaycareMon(daycare, i);
        BoxPokemon *boxMon = DaycareMon_GetBoxMon(daycareMon);

        if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, nullptr) != SPECIES_NONE) {
            count++;
        }
    }

    return count;
}


int DaycareMon_GiveExperience(DaycareMon *daycareMon) {
    return daycareMon->boxMon.level;
}
