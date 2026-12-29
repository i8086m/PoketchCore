#include "pokemon.h"

#include <stdio.h>

#include "narc.h"
#include "struct_defs/daycare.h"


u32 BoxPokemon_GetValue(BoxPokemon *boxMon, enum PokemonDataParam param, void *dest) {
    u32 result = 0;

    switch (param) {
        case MON_DATA_IS_EGG:
            result = boxMon->isEgg;
            break;
        case MON_DATA_SPECIES_OR_EGG:
            result = boxMon->species;
            if (result != SPECIES_NONE && boxMon->isEgg) {
                result = SPECIES_EGG;
            }
            break;
        case MON_DATA_FORM:
            result = boxMon->form;
            break;
        case MON_DATA_SPECIES:
            result = boxMon->species;
            break;
        case MON_DATA_FRIENDSHIP:
            result = boxMon->friendship;
            break;
        case MON_DATA_HELD_ITEM:
            result = boxMon->heldItem;
            break;
        default:
            printf("What?\n");
            result = 0;
    }

    return result;
}

u32 Pokemon_GetValue(Pokemon *mon, enum PokemonDataParam param, void *dest) {
    u32 result = 0;

    switch (param) {
        case MON_DATA_STATUS:
            result = mon->party.status;
            break;
        case MON_DATA_HP:
            result = mon->party.hp;
            break;
        case MON_DATA_MAX_HP:
            result = mon->party.maxHP;
            break;
        default:
            result = BoxPokemon_GetValue(&mon->box, param, dest);
            break;
    }

    return result;
}


u8 BoxPokemon_GetGender(BoxPokemon *boxMon) {
    return boxMon->gender;
}

// Only used in Calculator when national dex is not obtained
u16 Pokemon_NationalDexNumber(u16 sinnohDexNumber) {
    return 0;
}

BoxPokemon *Pokemon_GetBoxPokemon(Pokemon *mon) {
    return &mon->box;
}

u16 BoxPokemon_IconFormOffset(const BoxPokemon *boxMon) {
    u32 speciesOrEgg = BoxPokemon_GetValue((BoxPokemon *) boxMon, MON_DATA_SPECIES_OR_EGG, NULL);

    switch (speciesOrEgg) {
        case SPECIES_UNOWN:
        case SPECIES_DEOXYS:
        case SPECIES_BURMY:
        case SPECIES_WORMADAM:
        case SPECIES_SHELLOS:
        case SPECIES_GASTRODON:
        case SPECIES_GIRATINA:
        case SPECIES_SHAYMIN:
        case SPECIES_ROTOM:
            return BoxPokemon_GetValue((BoxPokemon *) boxMon, MON_DATA_FORM, NULL);
    }

    return 0;
}

BOOL BoxPokemon_EnterDecryptionContext(BoxPokemon *boxMon) {
    return TRUE;
}

BOOL BoxPokemon_ExitDecryptionContext(BoxPokemon *boxMon, BOOL reencrypt) {
    return TRUE;
}

BOOL Pokemon_EnterDecryptionContext(Pokemon *boxMon) {
    return TRUE;
}

BOOL Pokemon_ExitDecryptionContext(Pokemon *boxMon, BOOL reencrypt) {
    return TRUE;
}
