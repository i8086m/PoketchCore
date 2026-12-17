#include "trainer_info.h"
#include "genders.h"

TrainerInfo *SaveData_GetTrainerInfo(SaveData *saveData) {
    static TrainerInfo trainerInfo = {.gender = GENDER_FEMALE};
    return &trainerInfo;
}

u32 TrainerInfo_Gender(const TrainerInfo *info) {
    return info->gender;
}
