#include "nitro/nitro.h"

#include "poketch/calendar/graphics.h"
#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/poketch.h"
#include "platinum/rtc.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"


#define DAY_HITBOX(x, y) { .rect = { \
    .top =    ((5 + (CALENDAR_CELL_WIDTH_TILES  + 1) * x) * TILE_WIDTH_PIXELS), \
    .bottom = ((5 + (CALENDAR_CELL_WIDTH_TILES  + 1) * x + CALENDAR_CELL_WIDTH_TILES) * TILE_WIDTH_PIXELS), \
    .left =   ((4 + (CALENDAR_CELL_HEIGHT_TILES + 1) * y) * TILE_HEIGHT_PIXELS), \
    .right =  ((4 + (CALENDAR_CELL_HEIGHT_TILES + 1) * y + CALENDAR_CELL_HEIGHT_TILES) * TILE_HEIGHT_PIXELS) } }


typedef struct PoketchCalendar {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    CalendarData calendar;
    CalendarGraphics *graphics;
    PoketchSystem *poketchSys;
    Poketch *poketch;
    PoketchButtonManager *buttonManager;
    uint32_t buttonState;
    uint32_t touchedCell;
    uint32_t firstDayPosition;
    uint32_t lastDayPosition;
} PoketchCalendar;

typedef bool (*StateFunc)(PoketchCalendar *);

enum CalendarState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void Calendar_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchCalendar *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchCalendar *appData);

static void Exit(void *appData);

static void TouchCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appID);

static void InitCalendarData(CalendarData *calendar, PoketchCalendar *appData, const RTCDate *date);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchCalendar *appData, enum CalendarState newState);

static bool State_LoadApp(PoketchCalendar *appData);

static bool State_UpdateApp(PoketchCalendar *appData);

static bool State_UnloadApp(PoketchCalendar *appData);

void Calendar_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchCalendar *calendar = Heap_Alloc(sizeof(PoketchCalendar));

    if (calendar != nullptr) {
        if (Init(calendar, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, calendar, 1) != nullptr) {
                *appData = calendar;
                return true;
            }
        }

        Heap_Free(calendar);
    }

    return false;
}

static bool Init(PoketchCalendar *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    static const TouchScreenRect sHitboxes[] = {
        DAY_HITBOX(0, 0), DAY_HITBOX(0, 1), DAY_HITBOX(0, 2), DAY_HITBOX(0, 3), DAY_HITBOX(0, 4), DAY_HITBOX(0, 5), DAY_HITBOX(0, 6),
        DAY_HITBOX(1, 0), DAY_HITBOX(1, 1), DAY_HITBOX(1, 2), DAY_HITBOX(1, 3), DAY_HITBOX(1, 4), DAY_HITBOX(1, 5), DAY_HITBOX(1, 6),
        DAY_HITBOX(2, 0), DAY_HITBOX(2, 1), DAY_HITBOX(2, 2), DAY_HITBOX(2, 3), DAY_HITBOX(2, 4), DAY_HITBOX(2, 5), DAY_HITBOX(2, 6),
        DAY_HITBOX(3, 0), DAY_HITBOX(3, 1), DAY_HITBOX(3, 2), DAY_HITBOX(3, 3), DAY_HITBOX(3, 4), DAY_HITBOX(3, 5), DAY_HITBOX(3, 6),
        DAY_HITBOX(4, 0), DAY_HITBOX(4, 1), DAY_HITBOX(4, 2), DAY_HITBOX(4, 3), DAY_HITBOX(4, 4), DAY_HITBOX(4, 5), DAY_HITBOX(4, 6),
        DAY_HITBOX(5, 0), DAY_HITBOX(5, 1),
    };

    RTCDate todaysDate;

    GetCurrentDate(&todaysDate);
    appData->poketch = PoketchSystem_GetPoketchData(poketchSys);
    InitCalendarData(&appData->calendar, appData, &todaysDate);

    appData->firstDayPosition = appData->calendar.days[0].calendarCell;
    appData->lastDayPosition = appData->firstDayPosition + (appData->calendar.daysInMonth - 1);

    if (PoketchCalendarGraphics_New(&appData->graphics, &appData->calendar, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->buttonManager = PoketchButtonManager_New(sHitboxes, NELEMS(sHitboxes), TouchCallback, appData);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void InitCalendarData(CalendarData *calendar, PoketchCalendar *appData, const RTCDate *date) {
    static const uint8_t daysInMonth[12] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };

    calendar->month = date->month;
    calendar->currentDay = date->day;
    calendar->daysInMonth = daysInMonth[calendar->month - 1];

    if (calendar->month == 2) {
        if (date->year % 400 == 0 || date->year % 100 != 0 && date->year % 4 == 0) {
            calendar->daysInMonth = 29;
        }
    }

    uint32_t firstDayOfMonth = date->week + (RTC_WEEK_MAX - ((date->day - 1) % RTC_WEEK_MAX));

    if (firstDayOfMonth >= RTC_WEEK_MAX) {
        firstDayOfMonth %= RTC_WEEK_MAX;
    }

    for (uint32_t i = 0; i < calendar->daysInMonth; i++) {
        calendar->days[i].num = i + 1;
        calendar->days[i].isMarked = Poketch_CalendarMarked(appData->poketch, calendar->month, i + 1);
        calendar->days[i].calendarCell = firstDayOfMonth + i;
    }
}

static void Free(PoketchCalendar *appData) {
    PoketchButtonManager_Free(appData->buttonManager);
    PoketchCalendarGraphics_Free(appData->graphics);

    Heap_Free(appData);
}

static void TouchCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchCalendar *calendar = appData;

    calendar->touchedCell = buttonID;
    calendar->buttonState = buttonState;
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchCalendar *calendar = appData;

    if (calendar->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(calendar->poketchSys, calendar->buttonManager);

        if (stateFuncs[calendar->state](calendar)) {
            PoketchSystem *ps = calendar->poketchSys;
            Free(calendar);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchCalendar *) appData)->shouldExit = true;
}

static void ChangeState(PoketchCalendar *appData, enum CalendarState newState) {
    if (!appData->shouldExit) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchCalendar *appData) {
    switch (appData->subState) {
        case 0:
            PoketchCalendarGraphics_StartTask(appData->graphics, CALENDAR_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchCalendarGraphics_TaskIsNotActive(appData->graphics, CALENDAR_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchCalendar *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
                appData->buttonState = BUTTON_MANAGER_STATE_NULL;

                if (appData->touchedCell >= appData->firstDayPosition && appData->touchedCell <= appData->lastDayPosition) {
                    int dayIndex = (appData->touchedCell - appData->firstDayPosition);

                    if (Poketch_CalendarMarked(appData->poketch, appData->calendar.month, dayIndex + 1)) {
                        Poketch_ClearCalendarMark(appData->poketch, appData->calendar.month, dayIndex + 1);
                    } else {
                        Poketch_SetCalendarMark(appData->poketch, appData->calendar.month, dayIndex + 1);
                    }

                    appData->calendar.days[dayIndex].isMarked ^= 1;
                    appData->calendar.updatedIndex = dayIndex;
                    PoketchCalendarGraphics_StartTask(appData->graphics, CALENDAR_GRAPHICS_UPDATE);
                    appData->subState++;
                }
            }
            break;
        case 1:
            if (PoketchCalendarGraphics_TaskIsNotActive(appData->graphics, CALENDAR_GRAPHICS_UPDATE)) {
                appData->subState = 0;
            }
            break;
    }

    return false;
}

static bool State_UnloadApp(PoketchCalendar *appData) {
    switch (appData->subState) {
        case 0:
            PoketchCalendarGraphics_StartTask(appData->graphics, CALENDAR_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchCalendarGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}
