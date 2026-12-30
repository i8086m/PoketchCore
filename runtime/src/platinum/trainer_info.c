#include "trainer_info.h"
#include "enums/genders.h"


static TrainerInfo sTrainerInfo = {
    .gender = GENDER_FEMALE
};

u32 TrainerInfo_Gender() {
    return sTrainerInfo.gender;
}
