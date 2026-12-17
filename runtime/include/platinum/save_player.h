#pragma once

#include "play_time.h"
#include "savedata.h"
#include "trainer_info.h"

typedef struct PlayerSave {
    u16 coins;
    PlayTime playTime;
    u8 padding_2A[2];
} PlayerSave;

int Player_SaveSize();

void Player_Init(PlayerSave *player);
