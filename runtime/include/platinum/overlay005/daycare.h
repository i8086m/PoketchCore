#ifndef POKEPLATINUM_DAYCARE_H
#define POKEPLATINUM_DAYCARE_H

#include "struct_defs/daycare.h"

#include "field/field_system_decl.h"

#include "party.h"
#include "pokemon.h"
#include "savedata.h"

#include "trainer_info.h"

u8 Daycare_CountMons(Daycare *daycare);

void Daycare_MoveToEmptySlotFromParty(Party *party, int partySlot, Daycare *daycare, SaveData *saveData);

int BoxPokemon_GiveExperience(BoxPokemon *boxMon, u32 givenExp);

int DaycareMon_GiveExperience(DaycareMon *daycareMon);

void Daycare_ResetPersonalityAndStepCounter(Daycare *daycare);

BOOL Daycare_Update(Daycare *daycare, Party *param1, FieldSystem *fieldSystem);

Pokemon *Party_GetFirstEgg(Party *party);

u8 Daycare_GetState(Daycare *daycare);

u32 Daycare_GetCompatibilityLevel(Daycare *daycare);

void Egg_CreateHatchedMon(Pokemon *egg, enum HeapID heapID);

u32 BoxMon_GetPairDaycareCompatibilityLevel(BoxPokemon **boxMonPair);

#endif // POKEPLATINUM_DAYCARE_H
