#ifndef POKEPLATINUM_POKETCH_MAP_H
#define POKEPLATINUM_POKETCH_MAP_H

#include "enums/fieldmap.h"

void PoketchMap_GetPositionOnMap(u32 playerX, u32 playerY, float *mapX, float *mapY);
void PoketchMap_GetHiddenLocationPosition(int hiddenLocation, float *mapX, float *mapY);
BOOL PoketchMap_GetPositionFromMapID(enum MapFileID mapID, float *x, float *y);

#endif // POKEPLATINUM_POKETCH_MAP_H
