#include "daycare_save.h"


#include "pokemon.h"
#include "savedata.h"


DaycareMon *Daycare_GetDaycareMon(Daycare *daycare, int slot) {
    return &daycare->mons[slot];
}

BoxPokemon *DaycareMon_GetBoxMon(DaycareMon *daycareMon) {
    return &daycareMon->boxMon;
}

BOOL Daycare_HasEgg(const Daycare *daycare) {
    //return FALSE;
    return daycare->offspringPersonality != 0;
}

Daycare *SaveData_GetDaycare(SaveData *saveData) {
    static Daycare sDaycare = {};
    return &sDaycare;
}
