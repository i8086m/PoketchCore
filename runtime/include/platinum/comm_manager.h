#ifndef POKEPLATINUM_COMM_MANAGER_H
#define POKEPLATINUM_COMM_MANAGER_H


#include "savedata.h"

void CommManager_InitializePoketchLinkSearch(SaveData *saveData);

void CommManager_EndPoketchLinkSearch(void);

BOOL CommManager_IsPoketchSearching(void);

#endif // POKEPLATINUM_COMM_MANAGER_H
