#pragma once

#include "platinum/pokemon.h"


/**
 * @brief Get the index of the sprite-tiles file used for a given BoxPokemon.
 *
 * @param boxMon
 * @return Index of the sprite-tiles file for this Pokemon in pl_poke_icon.narc
 */
uint32_t BoxPokemon_IconSpriteIndex(const BoxPokemon *boxMon);

/**
 * @brief Get the index of the sprite-tiles file used for a given Pokemon.
 *
 * @param mon
 * @return Index of the sprite-tiles file for this Pokemon in pl_poke_icon.narc
 */
uint32_t Pokemon_IconSpriteIndex(Pokemon *mon);

/**
 * @brief Get the index of the sprite-tiles file used for a given combination
 * of species+form and whether or not the Pokemon is in an egg.
 *
 * @param species
 * @param isEgg
 * @param form
 * @return Index of the sprite-tiles file for the given tuple in pl_poke_icon.narc
 */
uint32_t PokeIconSpriteIndex(uint32_t species, uint32_t isEgg, uint32_t form);

/**
 * @brief Get the form offset for a given BoxPokemon's icon.
 *
 * In essence, this is just a nice wrapper around BoxPokemon_GetForm for species
 * known to have alternate forms (visual or mechanical).
 *
 * @param boxMon
 * @return Form offset
 */
uint16_t BoxPokemon_IconFormOffset(const BoxPokemon *boxMon);

/**
 * @brief Get the index of the palette used by a given combination of species+form
 * and whether or not the Pokemon is in an egg.
 *
 * @param species
 * @param form
 * @param isEgg
 * @return Index in the shared palette file for all Pokemon icons.
 */
uint8_t PokeIconPaletteIndex(uint32_t species, uint32_t form, uint32_t isEgg);

/**
 * @brief Get the index of the palette used by a given BoxPokemon.
 *
 * @param boxMon
 * @return Index in the shared palette file for all Pokemon icons.
 */
uint8_t BoxPokemon_IconPaletteIndex(const BoxPokemon *boxMon);

/**
 * @brief Get the index of the palette used by a given Pokemon.
 *
 * @param mon
 * @return Index in the shared palette file for all Pokemon icons.
 */
uint8_t Pokemon_IconPaletteIndex(Pokemon *mon);

/**
 * @brief Get the file-index of the shared palettes file in pl_poke_icon.narc.
 *
 * @return File-index of the shared palettes file
 */
uint32_t PokeIconPalettesFileIndex();
