#include "pokemon.h"

#include "pokedex.h"
#include "struct_defs/daycare.h"


u32 Pokemon_GetValue(Pokemon *mon, enum PokemonDataParam param, void *dest) {
    return 0;
}

u8 BoxPokemon_GetGender(BoxPokemon *boxMon) {
    return 0;
}

int DaycareMon_GiveExperience(DaycareMon *daycareMon) {
    return 0;
}

void Pokemon_Init(Pokemon *mon) {
}

u16 Pokemon_NationalDexNumber(u16 sinnohDexNumber) {
    u16 result = 0;

    if (sinnohDexNumber <= REGIONAL_DEX_COUNT) {
        NARC_ReadFromMemberByIndexPair(&result, NARC_INDEX_POKETOOL__SHINZUKAN, 0, sinnohDexNumber * 2, 2);
    }

    return result;
}

u32 BoxPokemon_GetValue(BoxPokemon *boxMon, enum PokemonDataParam param, void *dest) {
    return 0;
}

BoxPokemon *Pokemon_GetBoxPokemon(Pokemon *mon) {
    BoxPokemon *boxMon = nullptr;
    return boxMon;
}

u16 BoxPokemon_IconFormOffset(const BoxPokemon *boxMon) {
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
