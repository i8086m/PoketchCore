#pragma once

#include "constants/string.h"

#include "struct_defs/trainer_data.h"

#include "charcode.h"

typedef struct Trainer {
    TrainerHeader header;
    charcode_t name[TRAINER_NAME_LEN + 1];
} Trainer;
