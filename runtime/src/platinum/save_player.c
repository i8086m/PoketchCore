#include "save_player.h"

#include <nitro.h>
#include <string.h>


#include "game_options.h"
#include "play_time.h"
#include "savedata.h"
#include "trainer_info.h"

int Player_SaveSize(void)
{
    return sizeof(PlayerSave);
}

void Player_Init(PlayerSave *player)
{
    MI_CpuClearFast(player, sizeof(PlayerSave));

    PlayTime_Init(&player->playTime);
}




PlayTime *SaveData_GetPlayTime(SaveData *saveData)
{
    PlayTime *playtime = nullptr;
    return playtime;
}


TrainerInfo *SaveData_GetTrainerInfo(SaveData *saveData) {
    TrainerInfo *trainerInfo = nullptr;
    return trainerInfo;
}