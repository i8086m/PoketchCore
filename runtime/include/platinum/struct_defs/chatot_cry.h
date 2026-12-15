#pragma once

#define CHATOT_CRY_SIZE 1000

typedef struct ChatotCry {
    BOOL valid;
    s8 audioData[CHATOT_CRY_SIZE];
} ChatotCry;
