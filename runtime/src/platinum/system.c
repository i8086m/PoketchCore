#include "system.h"

#include "nitro/pad/common/pad.h"
#include <string.h>

#include "constants/graphics.h"
#include "constants/heap.h"

#include "heap.h"
#include "math_util.h"
#include "sys_task_manager.h"
#include "nitro/fs/file.h"
#include "nitro/spi/ARM9/tp.h"

#define MAIN_TASK_MAX        160
#define VBLANK_TASK_MAX      32
#define POST_VBLANK_TASK_MAX 32
#define PRINT_TASK_MAX       4

#define CACHE_ENTRY_MAX 128

typedef struct CacheEntry {
    void *data;
    u32 hash;
} CacheEntry;

static void VBlankIntr();

static void DummyVBlankIntr();

static void ApplyButtonModeToInput();

System gSystem;


// Frame IRq
static void VBlankIntr() {
    //OS_SetIrqCheckFlag(OS_IE_V_BLANK);
    //MI_WaitDma(GX_DEFAULT_DMAID);
    SysTaskManager_ExecuteTasks(gSystem.vBlankTaskMgr);
}

void InitSystem() {
    gSystem.mainTaskMgr = SysTaskManager_Init(MAIN_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(MAIN_TASK_MAX), 4));
    gSystem.vBlankTaskMgr = SysTaskManager_Init(VBLANK_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(VBLANK_TASK_MAX), 4));
    gSystem.postVBlankTaskMgr = SysTaskManager_Init(POST_VBLANK_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(POST_VBLANK_TASK_MAX), 4));
    gSystem.printTaskMgr = SysTaskManager_Init(PRINT_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(PRINT_TASK_MAX), 4));
}


void *ReadFileToHeap(enum HeapID heapID, const char *filename) {
    FSFile file;
    FS_InitFile(&file);

    void *buf;
    if (FS_OpenFile(&file, filename)) {
        u32 length = FS_GetLength(&file);
        buf = Heap_Alloc(heapID, length);
        if (buf != NULL) {
            if (FS_ReadFile(&file, buf, length) != length) {
                Heap_FreeExplicit(heapID, buf);
                buf = NULL;
            }
        }

        FS_CloseFile(&file);
    } else {
        buf = NULL;
    }

    return buf;
}



void InitKeypadAndTouchpad() {
    gSystem.buttonMode = 0;
    gSystem.heldKeysRaw = 0;
    gSystem.pressedKeysRaw = 0;
    gSystem.pressedKeysRepeatableRaw = 0;
    gSystem.heldKeys = 0;
    gSystem.pressedKeys = 0;
    gSystem.pressedKeysRepeatable = 0;
    gSystem.autorepeatTimer = 0;
    gSystem.autorepeatRate = 4;
    gSystem.autorepeatDelay = 8;
    gSystem.touchX = 0;
    gSystem.touchY = 0;
    gSystem.touchPressed = 0;
    gSystem.touchHeld = 0;
    gSystem.touchAutoSampling = FALSE;
}


void ReadKeypadAndTouchpad() {
    TPData tpRaw;
    TPData tp;

    const u32 padRead = PAD_Read();

    gSystem.pressedKeysRaw = padRead & (padRead ^ gSystem.heldKeysRaw);
    gSystem.pressedKeysRepeatableRaw = gSystem.pressedKeysRaw;

    if (padRead != 0 && gSystem.heldKeysRaw == padRead) {
        if (--gSystem.autorepeatTimer == 0) {
            gSystem.pressedKeysRepeatableRaw = padRead;
            gSystem.autorepeatTimer = gSystem.autorepeatRate;
        }
    } else {
        gSystem.autorepeatTimer = gSystem.autorepeatDelay;
    }

    gSystem.heldKeysRaw = padRead;

    gSystem.pressedKeys = gSystem.pressedKeysRaw;
    gSystem.heldKeys = gSystem.heldKeysRaw;
    gSystem.pressedKeysRepeatable = gSystem.pressedKeysRepeatableRaw;

    ApplyButtonModeToInput();

    /*
    if (gSystem.touchAutoSampling == FALSE) {
        while (TP_RequestRawSampling(&tpRaw) != FALSE);
    } else {
        TP_GetLatestRawPointInAuto(&tpRaw);
    }*/

    //TP_GetCalibratedPoint(&tp, &tpRaw);



    if (tp.validity == TP_VALIDITY_VALID) {
        gSystem.touchX = tp.x;
        gSystem.touchY = tp.y;
    } else {
        if (gSystem.touchHeld) {
            switch (tp.validity) {
                case TP_VALIDITY_INVALID_X:
                    gSystem.touchY = tp.y;
                    break;
                case TP_VALIDITY_INVALID_Y:
                    gSystem.touchX = tp.x;
                    break;
                case TP_VALIDITY_INVALID_XY:
                    break;
                default:
                    break;
            }
        } else {
            tp.touch = 0;
        }
    }

    gSystem.touchPressed = (u16) (tp.touch & (tp.touch ^ gSystem.touchHeld));
    gSystem.touchHeld = tp.touch;
}

#define CONVERT_KEY(member, convertFrom, convertTo) \
    {                                               \
        if (member & convertFrom) {                 \
            member |= convertTo;                    \
        }                                           \
    }
#define SWAP_KEY(member, swapA, swapB)        \
    {                                         \
        u32 tmp = 0;                          \
        if (member & swapA) {                 \
            tmp |= swapB;                     \
        }                                     \
        if (member & swapB) {                 \
            tmp |= swapA;                     \
        }                                     \
        member &= ((swapA | swapB) ^ 0xFFFF); \
        member |= tmp;                        \
    }
#define CLEAR_KEY(member, key)    \
    {                             \
        member &= (key ^ 0xFFFF); \
    }

static void ApplyButtonModeToInput() {
    switch (gSystem.buttonMode) {
        default: case BUTTON_MODE_NORMAL:
            break;

        case BUTTON_MODE_START_IS_X: CONVERT_KEY(gSystem.pressedKeys, PAD_BUTTON_START, PAD_BUTTON_X);
            CONVERT_KEY(gSystem.heldKeys, PAD_BUTTON_START, PAD_BUTTON_X);
            CONVERT_KEY(gSystem.pressedKeysRepeatable, PAD_BUTTON_START, PAD_BUTTON_X);
            break;

        case BUTTON_MODE_SWAP_XY: SWAP_KEY(gSystem.pressedKeys, PAD_BUTTON_X, PAD_BUTTON_Y);
            SWAP_KEY(gSystem.heldKeys, PAD_BUTTON_X, PAD_BUTTON_Y);
            SWAP_KEY(gSystem.pressedKeysRepeatable, PAD_BUTTON_X, PAD_BUTTON_Y);
            break;

        case BUTTON_MODE_L_IS_A: CONVERT_KEY(gSystem.pressedKeys, PAD_BUTTON_L, PAD_BUTTON_A);
            CONVERT_KEY(gSystem.heldKeys, PAD_BUTTON_L, PAD_BUTTON_A);
            CONVERT_KEY(gSystem.pressedKeysRepeatable, PAD_BUTTON_L, PAD_BUTTON_A);
            CLEAR_KEY(gSystem.pressedKeys, (PAD_BUTTON_L | PAD_BUTTON_R));
            CLEAR_KEY(gSystem.heldKeys, (PAD_BUTTON_L | PAD_BUTTON_R));
            CLEAR_KEY(gSystem.pressedKeysRepeatable, (PAD_BUTTON_L | PAD_BUTTON_R));
            break;
    }
}

void SetAutorepeat(int rate, int delay) {
    gSystem.autorepeatRate = rate;
    gSystem.autorepeatDelay = delay;
}


