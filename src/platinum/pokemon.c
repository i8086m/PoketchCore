#include "platinum/pokemon.h"

#include <stdio.h>

#include "platinum/narc.h"


uint32_t BoxPokemon_GetValue(BoxPokemon *boxMon, enum PokemonDataParam param, void *dest) {
    uint32_t result = 0;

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
        case MON_DATA_HAS_ITEM:
            result = boxMon->hasItem;
            break;
        default:
            printf("What?\n");
            result = 0;
    }

    return result;
}

uint32_t Pokemon_GetValue(Pokemon *mon, enum PokemonDataParam param, void *dest) {
    uint32_t result = 0;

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


uint8_t BoxPokemon_GetGender(BoxPokemon *boxMon) {
    return boxMon->gender;
}

// Only used in Calculator when national dex is not obtained
uint16_t Pokemon_NationalDexNumber(uint16_t sinnohDexNumber) {
    return 0;
}

BoxPokemon *Pokemon_GetBoxPokemon(Pokemon *mon) {
    return &mon->box;
}

uint16_t BoxPokemon_IconFormOffset(const BoxPokemon *boxMon) {
    uint32_t speciesOrEgg = BoxPokemon_GetValue((BoxPokemon *) boxMon, MON_DATA_SPECIES_OR_EGG, nullptr);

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
            return BoxPokemon_GetValue((BoxPokemon *) boxMon, MON_DATA_FORM, nullptr);
    }

    return 0;
}

bool BoxPokemon_EnterDecryptionContext(BoxPokemon *boxMon) {
    return true;
}

bool BoxPokemon_ExitDecryptionContext(BoxPokemon *boxMon, bool reencrypt) {
    return true;
}

bool Pokemon_EnterDecryptionContext(Pokemon *boxMon) {
    return true;
}

bool Pokemon_ExitDecryptionContext(Pokemon *boxMon, bool reencrypt) {
    return true;
}
