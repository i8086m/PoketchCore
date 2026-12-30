#include "trainer_info.h"
#include "enums/genders.h"


static TrainerInfo sTrainerInfo = {
    .gender = GENDER_FEMALE
};

uint32_t TrainerInfo_Gender() {
    return sTrainerInfo.gender;
}
