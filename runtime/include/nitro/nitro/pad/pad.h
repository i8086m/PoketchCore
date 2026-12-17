#pragma once

#include <nitro/types.h>


#define PAD_BUTTON_A            0x0001
#define PAD_BUTTON_B            0x0002
#define PAD_BUTTON_SELECT       0x0004
#define PAD_BUTTON_START        0x0008
#define PAD_KEY_RIGHT           0x0010
#define PAD_KEY_LEFT            0x0020
#define PAD_KEY_UP              0x0040
#define PAD_KEY_DOWN            0x0080
#define PAD_BUTTON_R            0x0100
#define PAD_BUTTON_L            0x0200
#define PAD_BUTTON_X            0x0400
#define PAD_BUTTON_Y            0x0800
#define PAD_BUTTON_DEBUG        0x2000

u16 PAD_Read();
