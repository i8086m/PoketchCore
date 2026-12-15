#pragma once

#include "game_options.h"
#include "play_time.h"
#include "savedata.h"
#include "trainer_info.h"

typedef struct PlayerSave {
    Options options; // u16 bitfield
    // u8 padding_02[2]; // implicit padding in vanilla
    u16 coins;
    PlayTime playTime;
    u8 padding_2A[2];
} PlayerSave;

int Player_SaveSize();

void Player_Init(PlayerSave *player);
