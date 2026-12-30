#ifndef POKEPLATINUM_POKETCH_CALENDAR_GRAPHICS_H
#define POKEPLATINUM_POKETCH_CALENDAR_GRAPHICS_H

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"

#define CALENDAR_TASK_SLOTS 4

#define CALENDAR_CELL_WIDTH_TILES  2
#define CALENDAR_CELL_HEIGHT_TILES 2

typedef struct CalendarData {
    uint32_t month;
    uint32_t daysInMonth;
    uint32_t currentDay;

    struct {
        uint16_t num;
        uint8_t calendarCell;
        uint8_t isMarked;
    } days[31];

    uint32_t updatedIndex;
} CalendarData;

typedef struct CalendarGraphics {
    const CalendarData *calendar;
    BgConfig *bgConfig;
    uint32_t activeTasks[POKETCH_TASK_SLOT_BASE + CALENDAR_TASK_SLOTS];
    PoketchAnimation_AnimationManager *animMan;
    PoketchAnimation_AnimatedSpriteData *sprite;
    PoketchAnimation_SpriteData spriteData;
} CalendarGraphics;

enum CalendarGraphicsTask {
    CALENDAR_GRAPHICS_INIT = 0,
    CALENDAR_GRAPHICS_FREE,
    CALENDAR_GRAPHICS_UPDATE,
};

bool PoketchCalendarGraphics_New(CalendarGraphics **dest, const CalendarData *calendar, BgConfig *bgConfig);

void PoketchCalendarGraphics_Free(CalendarGraphics *graphics);

void PoketchCalendarGraphics_StartTask(CalendarGraphics *graphics, enum CalendarGraphicsTask taskID);

bool PoketchCalendarGraphics_TaskIsNotActive(CalendarGraphics *graphics, enum CalendarGraphicsTask taskID);

bool PoketchCalendarGraphics_NoActiveTasks(CalendarGraphics *graphics);

#endif // POKEPLATINUM_POKETCH_CALENDAR_GRAPHICS_H
