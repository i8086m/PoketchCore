#include "pokemon_icon.h"

#include <nitro.h>
#include <string.h>

#include "pokemon.h"

#include "res/pokemon/pl_poke_icon.naix"
#include "res/pokemon/species_icon_palettes.h"

static uint32_t IconTilesIndex(uint32_t icon) {
    return icon + icon_00000_NCGR;
}

uint32_t BoxPokemon_IconSpriteIndex(const BoxPokemon *boxMon) {
    return PokeIconSpriteIndex(boxMon->species, boxMon->isEgg, boxMon->isEgg);
}

uint32_t Pokemon_IconSpriteIndex(Pokemon *mon) {
    return BoxPokemon_IconSpriteIndex(Pokemon_GetBoxPokemon(mon));
}

uint32_t PokeIconSpriteIndex(uint32_t species, uint32_t isEgg, uint32_t form) {
    if (isEgg == TRUE) {
        if (species == SPECIES_MANAPHY) {
            return IconTilesIndex(ICON_MANAPHY_EGG);
        }

        return IconTilesIndex(ICON_EGG);
    }


    if (form != 0) {
        if (species == SPECIES_DEOXYS) {
            return IconTilesIndex(ICON_DEOXYS_ATTACK) + form - 1;
        }

        if (species == SPECIES_UNOWN) {
            return IconTilesIndex(ICON_UNOWN_B) + form - 1;
        }

        if (species == SPECIES_BURMY) {
            return IconTilesIndex(ICON_BURMY_SANDY) + form - 1;
        }

        if (species == SPECIES_WORMADAM) {
            return IconTilesIndex(ICON_WORMADAM_SANDY) + form - 1;
        }

        if (species == SPECIES_SHELLOS) {
            return IconTilesIndex(ICON_SHELLOS_EAST_SEA) + form - 1;
        }

        if (species == SPECIES_GASTRODON) {
            return IconTilesIndex(ICON_GASTRODON_EAST_SEA) + form - 1;
        }

        if (species == SPECIES_GIRATINA) {
            return IconTilesIndex(ICON_GIRATINA_ORIGIN) + form - 1;
        }

        if (species == SPECIES_SHAYMIN) {
            return IconTilesIndex(ICON_SHAYMIN_SKY) + form - 1;
        }

        if (species == SPECIES_ROTOM) {
            return IconTilesIndex(ICON_ROTOM_HEAT) + form - 1;
        }
    }

    if (species > NATIONAL_DEX_COUNT) {
        species = SPECIES_NONE;
    }

    return IconTilesIndex(species);
}


uint8_t PokeIconPaletteIndex(uint32_t species, uint32_t form, uint32_t isEgg) {
    if (isEgg == TRUE) {
        if (species == SPECIES_MANAPHY) {
            species = ICON_MANAPHY_EGG;
        } else {
            species = ICON_EGG;
        }
    } else if (species > NATIONAL_DEX_COUNT) {
        species = SPECIES_NONE;
    } else if (form != 0) {
        if (species == SPECIES_DEOXYS) {
            species = ICON_DEOXYS_ATTACK + form - 1;
        } else if (species == SPECIES_UNOWN) {
            species = ICON_UNOWN_A + form - 1;
        } else if (species == SPECIES_BURMY) {
            species = ICON_BURMY_SANDY + form - 1;
        } else if (species == SPECIES_WORMADAM) {
            species = ICON_WORMADAM_SANDY + form - 1;
        } else if (species == SPECIES_SHELLOS) {
            species = ICON_SHELLOS_EAST_SEA + form - 1;
        } else if (species == SPECIES_GASTRODON) {
            species = ICON_GASTRODON_EAST_SEA + form - 1;
        } else if (species == SPECIES_GIRATINA) {
            species = ICON_GIRATINA_ORIGIN + form - 1;
        } else if (species == SPECIES_SHAYMIN) {
            species = ICON_SHAYMIN_SKY + form - 1;
        } else if (species == SPECIES_ROTOM) {
            species = ICON_ROTOM_HEAT + form - 1;
        }
    }

    return sPokemonIconPaletteIndex[species];
}

uint8_t BoxPokemon_IconPaletteIndex(const BoxPokemon *boxMon) {
    uint32_t form = BoxPokemon_IconFormOffset(boxMon);
    uint32_t species = BoxPokemon_GetValue((BoxPokemon *) boxMon, MON_DATA_SPECIES, NULL);
    uint32_t isEgg = BoxPokemon_GetValue((BoxPokemon *) boxMon, MON_DATA_IS_EGG, NULL);

    return PokeIconPaletteIndex(species, form, isEgg);
}

uint8_t Pokemon_IconPaletteIndex(Pokemon *mon) {
    return BoxPokemon_IconPaletteIndex(Pokemon_GetBoxPokemon(mon));
}

uint32_t PokeIconPalettesFileIndex() {
    return shared_pals_NCLR;
}
