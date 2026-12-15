#include "system.h"

#include "nitro/pad/common/pad.h"
#include <string.h>

#include "constants/graphics.h"
#include "constants/heap.h"

#include "heap.h"
#include "math_util.h"
#include "sys_task_manager.h"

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

static void HBlankIntr();

static void SetHBlankEnabled(BOOL param0);

static void ApplyButtonModeToInput();

System gSystem;


// Should be running every frame I guess?
static void VBlankIntr() {
    //OS_SetIrqCheckFlag(OS_IE_V_BLANK);
    //MI_WaitDma(GX_DEFAULT_DMAID);
    SysTaskManager_ExecuteTasks(gSystem.vBlankTaskMgr);
    gSystem.frameCounter++;
}

static void DummyVBlankIntr() {
    //OS_SetIrqCheckFlag(OS_IE_V_BLANK);
    //MI_WaitDma(GX_DEFAULT_DMAID);
}

void SetDummyVBlankIntr() {
    // OS_DisableIrqMask(// OS_IE_V_BLANK);
    //OS_SetIrqFunction(OS_IE_V_BLANK, DummyVBlankIntr);
    // OS_EnableIrqMask(// OS_IE_V_BLANK);
}

void SetVBlankCallback(Callback cb, void *data) {
    gSystem.vblankCallback = cb;
    gSystem.vblankCallbackData = data;
}

void DisableHBlank() {
    SetHBlankEnabled(FALSE);
    gSystem.hblankCallback = NULL;
    gSystem.hblankCallbackData = NULL;
}

BOOL SetHBlankCallback(Callback cb, void *data) {
    if (cb == NULL) {
        SetHBlankEnabled(FALSE);
        gSystem.hblankCallback = NULL;
        gSystem.hblankCallbackData = NULL;
        return TRUE;
    } else {
        if (gSystem.hblankCallback == NULL) {
            gSystem.hblankCallbackData = data;
            gSystem.hblankCallback = cb;
            SetHBlankEnabled(TRUE);
            return TRUE;
        } else {
            return FALSE;
        }
    }
}

static void HBlankIntr() {
    if (gSystem.hblankCallback) {
        gSystem.hblankCallback(gSystem.hblankCallbackData);
    }
}

static void SetHBlankEnabled(BOOL enabled) {
    // OS_DisableIrq();
    if (!enabled) {
        OSIrqMask savedMask = // OS_GetIrqMask();
                // OS_DisableIrqMask(// OS_IE_H_BLANK);
                GX_HBlankIntr(FALSE);
    } else {
        OSIrqMask savedMask = // OS_GetIrqMask();
                // OS_SetIrqFunction(// OS_IE_H_BLANK, HBlankIntr);
                // OS_EnableIrqMask(// OS_IE_H_BLANK);
                GX_HBlankIntr(TRUE);
    }
    // OS_EnableIrq();
}

static const HeapParam sHeapInitParams[] = {
    {HEAP_SIZE_SYSTEM, OS_ARENA_MAIN}, {HEAP_SIZE_SAVE, OS_ARENA_MAIN}, {HEAP_SIZE_DEBUG, OS_ARENA_MAIN}, {HEAP_SIZE_APPLICATION, OS_ARENA_MAIN}
};


void InitSystem() {

    gSystem.mainTaskMgr = SysTaskManager_Init(MAIN_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(MAIN_TASK_MAX), 4));
    gSystem.vBlankTaskMgr = SysTaskManager_Init(VBLANK_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(VBLANK_TASK_MAX), 4));
    gSystem.postVBlankTaskMgr = SysTaskManager_Init(POST_VBLANK_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(POST_VBLANK_TASK_MAX), 4));
    gSystem.printTaskMgr = SysTaskManager_Init(PRINT_TASK_MAX, Heap_Alloc_Nitro(SysTaskManager_GetRequiredSize(PRINT_TASK_MAX), 4));

    gSystem.vblankCallback = NULL;
    gSystem.hblankCallback = NULL;
    gSystem.dummyCallback_10 = NULL;
    gSystem.dummyCallback_14 = NULL;
    gSystem.heapCanary = NULL;
    gSystem.vblankCounter = 0;
    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;

}

void InitVRAM() {
    GX_SetBankForLCDC(GX_VRAM_LCDC_ALL);
    MI_CpuClearFast((void *) HW_LCDC_VRAM, HW_LCDC_VRAM_SIZE);
    GX_DisableBankForLCDC();
    MI_CpuFillFast((void *) HW_OAM, 192, HW_OAM_SIZE);
    MI_CpuFillFast((void *) HW_DB_OAM, 192, HW_DB_OAM_SIZE);
    MI_CpuClearFast((void *) HW_PLTT, HW_PLTT_SIZE);
    MI_CpuClearFast((void *) HW_DB_PLTT, HW_DB_PLTT_SIZE);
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

void ReadFileToBuffer(const char *filename, void **buf) {
    FSFile file;
    FS_InitFile(&file);

    if (FS_OpenFile(&file, filename)) {
        u32 length = FS_GetLength(&file);
        if (*buf != NULL) {
            if (FS_ReadFile(&file, *buf, length) != length) {
                /* error not handled */
            }
        }

        FS_CloseFile(&file);
    }
}

CacheEntry sCache[CACHE_ENTRY_MAX];

void ClearUnusedSystemCache() {
    for (int i = CACHE_ENTRY_MAX - 1; i > -1; i--) {
        if (sCache[i].data != NULL) {
            Heap_Free(sCache[i].data);
            sCache[i].data = NULL;
            sCache[i].hash = 0;
        }
    }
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

    TP_Init();

    TPCalibrateParam touchCalibration;
    if (TP_GetUserInfo(&touchCalibration) == TRUE) {
        TP_SetCalibrateParam(&touchCalibration);
    } else {
        touchCalibration.x0 = 0x02AE;
        touchCalibration.y0 = 0x058C;
        touchCalibration.xDotSize = 0x0E25;
        touchCalibration.yDotSize = 0x1208;
        TP_SetCalibrateParam(&touchCalibration);
    }
}

void SetGBACartridgeVersion(int version) {
    gSystem.gbaCartridgeVersion = version;
}

void SleepLock(u8 mask) {
    gSystem.inhibitSleep |= mask;
}

void SleepUnlock(u8 mask) {
    gSystem.inhibitSleep &= ~(mask);
}

void ReadKeypadAndTouchpad() {
    TPData tpRaw;
    TPData tp;
    u32 padRead;

    if (PAD_DetectFold()) {
        // Can't press any buttons while the lid is closed.
        gSystem.pressedKeys = 0;
        gSystem.heldKeys = 0;
        gSystem.pressedKeysRepeatable = 0;
        gSystem.touchPressed = 0;
        gSystem.touchHeld = 0;
        return;
    }

    padRead = PAD_Read();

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

    if (gSystem.touchAutoSampling == FALSE) {
        while (TP_RequestRawSampling(&tpRaw) != FALSE);
    } else {
        TP_GetLatestRawPointInAuto(&tpRaw);
    }

    TP_GetCalibratedPoint(&tp, &tpRaw);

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

void ResetLock(u8 mask) {
    gSystem.inhibitReset |= mask;
}

void ResetUnlock(u8 mask) {
    gSystem.inhibitReset &= ~(mask);
}

#define HEAP_CANARY 0x2F93A1BC

void InitHeapCanary(enum HeapID heapID) {
    GF_ASSERT(gSystem.heapCanary == NULL);

    gSystem.heapCanary = Heap_AllocAtEnd(heapID, sizeof(u32));
    *(gSystem.heapCanary) = HEAP_CANARY;
}

void FreeHeapCanary() {
    GF_ASSERT(gSystem.heapCanary != NULL);

    *(gSystem.heapCanary) = 0;
    Heap_Free(gSystem.heapCanary);
    gSystem.heapCanary = NULL;
}

BOOL HeapCanaryOK() {
    // Explicit if required to match.
    if (gSystem.heapCanary && *gSystem.heapCanary == HEAP_CANARY) {
        return TRUE;
    }
    return FALSE;
}
