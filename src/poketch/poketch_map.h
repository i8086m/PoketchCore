#ifndef POKEPLATINUM_POKETCH_MAP_H
#define POKEPLATINUM_POKETCH_MAP_H

#include "platinum/enums/fieldmap.h"

void PoketchMap_GetPositionOnMap(uint32_t playerX, uint32_t playerY, uint32_t *mapX, uint32_t *mapY);

void PoketchMap_GetHiddenLocationPosition(int hiddenLocation, uint32_t *mapX, uint32_t *mapY);

bool PoketchMap_GetPositionFromMapID(enum MapFileID mapID, uint32_t *x, uint32_t *y);

#endif // POKEPLATINUM_POKETCH_MAP_H
