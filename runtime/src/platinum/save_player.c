#include "save_player.h"

#include <nitro.h>
#include <string.h>


#include "game_options.h"
#include "genders.h"
#include "play_time.h"
#include "savedata.h"
#include "trainer_info.h"
#include "nitro/mi/memory.h"

int Player_SaveSize() {
    return sizeof(PlayerSave);
}

void Player_Init(PlayerSave *player) {
    MI_CpuClearFast(player, sizeof(PlayerSave));

    PlayTime_Init(&player->playTime);
}


TrainerInfo *SaveData_GetTrainerInfo(SaveData *saveData) {
    static TrainerInfo trainerInfo = {.gender = GENDER_FEMALE};
    static BOOL initialized = FALSE;

    if (!initialized) {
        trainerInfo.gender = GENDER_FEMALE;
    }

    return &trainerInfo;
}
