#include "nitro/nitro.h"

#include "poketch/alarm_clock/graphics.h"
#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/poketch.h"
#include "platinum/rtc.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

#include "sound/pl_sound_data.naix"

#define BUTTON_SET_ALARM   0
#define BUTTON_EDIT_ALARM  1
#define BUTTON_HOUR_UP     2
#define BUTTON_HOUR_DOWN   3
#define BUTTON_MINUTE_UP   4
#define BUTTON_MINUTE_DOWN 5

typedef struct PoketchAlarmClock {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    AlarmClockData clockData;
    AlarmClockGraphics *graphics;
    PoketchSystem *poketchSys;
    Poketch *poketch;
    PoketchButtonManager *buttonManager;
    uint32_t pressedButton;
    uint32_t buttonState;
    RTCTime currentTime;
    bool alwaysFalse;
    bool currentTimeLoaded;
} PoketchAlarmClock;

typedef bool (*StateFunc)(PoketchAlarmClock *);

enum AlarmClockState {
    STATE_LOAD_APP = 0,
    STATE_EDITING_ALARM,
    STATE_ALARM_SET,
    STATE_ALARM_BLARING,
    STATE_SHUTDOWN,
};

void AlarmClock_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchAlarmClock *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchAlarmClock *appData);

static void Exit(void *appData);

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void InitCurrentTime(AlarmClockData *clockData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchAlarmClock *appData, enum AlarmClockState newState);

static bool State_LoadApp(PoketchAlarmClock *appData);

static bool State_EditingAlarm(PoketchAlarmClock *appData);

static bool State_AlarmSet(PoketchAlarmClock *appData);

static bool State_AlarmBlaring(PoketchAlarmClock *appData);

static bool State_UnloadApp(PoketchAlarmClock *appData);

static bool AlwaysFalse(PoketchAlarmClock *appData);

static void UpdateCurrentTime(PoketchAlarmClock *appData);

static bool GetCurrentTime(PoketchAlarmClock *appData, uint32_t *hour, uint32_t *minute);

static bool ActivateAlarm(AlarmClockData *clockData);

void AlarmClock_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchAlarmClock *alarmClock = Heap_Alloc(sizeof(PoketchAlarmClock));

    if (alarmClock != nullptr) {
        if (Init(alarmClock, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, alarmClock, 1) != nullptr) {
                *appData = alarmClock;
                return true;
            }
        }

        Heap_Free(alarmClock);
    }

    return false;
}

static bool Init(PoketchAlarmClock *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect sButtonHitBoxes[] = {
        [BUTTON_SET_ALARM] = {.rect = {.top = 72, .bottom = 104, .left = 176, .right = 208}},
        [BUTTON_EDIT_ALARM] = {.rect = {.top = 104, .bottom = 136, .left = 176, .right = 208}},
        [BUTTON_HOUR_UP] = {.rect = {.top = 112, .bottom = 128, .left = 64, .right = 80}},
        [BUTTON_HOUR_DOWN] = {.rect = {.top = 160, .bottom = 176, .left = 64, .right = 80}},
        [BUTTON_MINUTE_UP] = {.rect = {.top = 112, .bottom = 128, .left = 112, .right = 128}},
        [BUTTON_MINUTE_DOWN] = {.rect = {.top = 160, .bottom = 176, .left = 112, .right = 128}},
    };

    appData->poketch = PoketchSystem_GetPoketchData(poketchSys);
    appData->clockData.alarmSet = Poketch_IsAlarmSet(appData->poketch);

    uint32_t hour, minute;
    Poketch_AlarmTime(appData->poketch, &hour, &minute);

    appData->clockData.alarmHour = hour;
    appData->clockData.alarmMinute = minute;

    InitCurrentTime(&appData->clockData);

    if (PoketchAlarmClockGraphics_New(&appData->graphics, &appData->clockData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->buttonManager = PoketchButtonManager_New(sButtonHitBoxes, NELEMS(sButtonHitBoxes), ButtonCallback, appData);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        PoketchButtonManager_SetRepeatTime(appData->buttonManager, 2, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, 3, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, 4, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, 5, 4);

        appData->alwaysFalse = false;
        appData->currentTimeLoaded = false;
        appData->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void InitCurrentTime(AlarmClockData *clockData) {
    RTCTime time;

    RTC_GetCurrentTime(&time);

    if (time.hour >= 24) {
        time.hour %= 24;
    }

    if (time.minute >= 60) {
        time.hour %= 60;
    }

    clockData->currentHour = time.hour;
    clockData->currentMinute = time.minute;
}

static void Free(PoketchAlarmClock *appData) {
    PoketchButtonManager_Free(appData->buttonManager);
    PoketchAlarmClockGraphics_Free(appData->graphics);

    Heap_Free(appData);
}

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchAlarmClock *alarmClock = appData;

    alarmClock->pressedButton = buttonID;
    alarmClock->buttonState = buttonState;
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_EditingAlarm,
        State_AlarmSet,
        State_AlarmBlaring,
        State_UnloadApp
    };

    PoketchAlarmClock *alarmClock = appData;

    if (alarmClock->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(alarmClock->poketchSys, alarmClock->buttonManager);

        if (stateFuncs[alarmClock->state](alarmClock)) {
            PoketchSystem *ps = alarmClock->poketchSys;
            Free(alarmClock);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchAlarmClock *) appData)->shouldExit = true;
}

static void ChangeState(PoketchAlarmClock *appData, enum AlarmClockState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchAlarmClock *appData) {
    switch (appData->subState) {
        case 0:
            PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchAlarmClockGraphics_TaskIsNotActive(appData->graphics, ALARM_CLOCK_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);

                if (appData->clockData.alarmSet) {
                    ChangeState(appData, STATE_ALARM_SET);
                } else {
                    ChangeState(appData, STATE_EDITING_ALARM);
                }
            }
            break;
    }

    return false;
}

static bool State_EditingAlarm(PoketchAlarmClock *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton == BUTTON_SET_ALARM) {
                appData->clockData.alarmSet = true;
                InitCurrentTime(&appData->clockData);
                Poketch_SetAlarm(appData->poketch, true, appData->clockData.alarmHour, appData->clockData.alarmMinute);
                PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_SHOW_CURRENT_TIME);
                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                appData->subState++;
                break;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton == BUTTON_EDIT_ALARM) {
                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                break;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH || appData->buttonState == BUTTON_MANAGER_STATE_REPEAT) {
                switch (appData->pressedButton) {
                    case BUTTON_HOUR_UP:
                        if (++appData->clockData.alarmHour > 23) {
                            appData->clockData.alarmHour = 0;
                        }
                        break;
                    case BUTTON_HOUR_DOWN:
                        if (--appData->clockData.alarmHour < 0) {
                            appData->clockData.alarmHour = 23;
                        }
                        break;
                    case BUTTON_MINUTE_UP:
                        if (++appData->clockData.alarmMinute > 59) {
                            appData->clockData.alarmMinute = 0;
                        }
                        break;
                    case BUTTON_MINUTE_DOWN:
                        if (--appData->clockData.alarmMinute < 0) {
                            appData->clockData.alarmMinute = 59;
                        }
                        break;
                }

                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_UPDATE_DIGITS);
                break;
            }
            break;
        case 1:
            if (PoketchAlarmClockGraphics_TaskIsNotActive(appData->graphics, ALARM_CLOCK_GRAPHICS_SHOW_CURRENT_TIME)) {
                ChangeState(appData, STATE_ALARM_SET);
            }
            break;
    }

    return false;
}

static bool State_AlarmSet(PoketchAlarmClock *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            if (ActivateAlarm(&appData->clockData)) {
                ChangeState(appData, STATE_ALARM_BLARING);
                return false;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton == BUTTON_EDIT_ALARM) {
                appData->clockData.alarmSet = false;
                PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_ENTER_EDIT_MODE);
                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                ChangeState(appData, STATE_EDITING_ALARM);
                break;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton == BUTTON_SET_ALARM) {
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                break;
            }

            if (AlwaysFalse(appData) == false) {
                UpdateCurrentTime(appData);
            }

            uint32_t hour, minute;

            if (GetCurrentTime(appData, &hour, &minute)) {
                if (minute != appData->clockData.currentMinute) {
                    appData->clockData.currentMinute = minute;
                    appData->clockData.currentHour = hour;
                    PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_UPDATE_DIGITS);
                    appData->subState++;
                    break;
                }
            }
            break;
        case 1:
            if (PoketchAlarmClockGraphics_TaskIsNotActive(appData->graphics, ALARM_CLOCK_GRAPHICS_UPDATE_DIGITS)) {
                appData->subState = 0;
            }
            break;
    }

    return false;
}

static bool State_AlarmBlaring(PoketchAlarmClock *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_SOUND_ALARM);
            appData->subState++;
            break;
        case 1:
            if (ActivateAlarm(&appData->clockData) == false) {
                StopSoundingAlarm(appData->graphics);
                PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_SHOW_CURRENT_TIME);
                ChangeState(appData, STATE_ALARM_SET);
                return false;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton == BUTTON_EDIT_ALARM) {
                appData->clockData.alarmSet = false;
                StopSoundingAlarm(appData->graphics);
                PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_ENTER_EDIT_MODE);
                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
                ChangeState(appData, STATE_EDITING_ALARM);
                return false;
            }

            if (AlwaysFalse(appData) == false) {
                UpdateCurrentTime(appData);
            }

            uint32_t hour, minute;

            if (GetCurrentTime(appData, &hour, &minute)) {
                if (minute != appData->clockData.currentMinute) {
                    appData->clockData.currentMinute = minute;
                    appData->clockData.currentHour = hour;
                    PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_UPDATE_DIGITS);
                }
            }
            break;
    }

    return false;
}

static bool AlwaysFalse(PoketchAlarmClock *appData) {
    return appData->alwaysFalse;
}

static void UpdateCurrentTime(PoketchAlarmClock *appData) {
    if (appData->alwaysFalse == false) {
        RTC_GetCurrentTime(&appData->currentTime);
        appData->currentTimeLoaded = true;
    }
}

static bool GetCurrentTime(PoketchAlarmClock *appData, uint32_t *hour, uint32_t *minute) {
    if (appData->currentTimeLoaded) {
        *hour = appData->currentTime.hour;
        *minute = appData->currentTime.minute;
        return true;
    }

    return false;
}

static bool State_UnloadApp(PoketchAlarmClock *appData) {
    switch (appData->subState) {
        case 0:
            PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchAlarmClockGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static bool ActivateAlarm(AlarmClockData *clockData) {
    return clockData->currentHour == clockData->alarmHour && clockData->currentMinute == clockData->alarmMinute;
}
