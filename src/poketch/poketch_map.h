#ifndef POKEPLATINUM_POKETCH_MAP_H
#define POKEPLATINUM_POKETCH_MAP_H

#include "platinum/enums/fieldmap.h"

void PoketchMap_GetPositionOnMap(uint32_t playerX, uint32_t playerY, float *mapX, float *mapY);

void PoketchMap_GetHiddenLocationPosition(int hiddenLocation, float *mapX, float *mapY);

bool PoketchMap_GetPositionFromMapID(enum MapFileID mapID, float *x, float *y);

#endif // POKEPLATINUM_POKETCH_MAP_H
