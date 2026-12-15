#ifndef POKEPLATINUM_TRAINER_INFO_H
#define POKEPLATINUM_TRAINER_INFO_H
#include "savedata.h"


typedef struct TrainerInfo {
    u8 gender;
} TrainerInfo;

TrainerInfo *SaveData_GetTrainerInfo(SaveData *saveData);

u32 TrainerInfo_Gender(const TrainerInfo *info);


#endif // POKEPLATINUM_TRAINER_INFO_H
