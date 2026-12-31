#ifndef POKEPLATINUM_POKETCH_TASK_H
#define POKEPLATINUM_POKETCH_TASK_H

#include "platinum/sys_task_manager.h"

#define POKETCH_TASK_LIST_VALIDATOR 0x12345678 // If activeList[VALIDATOR_IDX] is not this value, tasks will not be added or removed.
#define POKETCH_EMPTY_TASK          0xFFFFFFFF

#define NUM_SLOTS_IDX          0
#define VALIDATOR_IDX          1
#define POKETCH_TASK_SLOT_BASE 2

typedef struct PoketchTask {
    uint32_t taskId;
    SysTaskFunc taskFunc;
    uint32_t extraDataSize;
} PoketchTask;

typedef struct PoketchTaskManager {
    uint32_t taskId;
    uint32_t poketchTaskState;
    void *taskData;
    void *extraData;
    const void *constTaskData;
    SysTask *task;
} PoketchTaskManager;

#include "platinum/bg_window.h"

void PoketchTask_InitActiveTaskList(uint32_t *activeList, uint32_t numTaskSlots);

bool PoketchTask_TaskIsNotActive(uint32_t *activeList, uint32_t taskId);

bool PoketchTask_NoActiveTasks(uint32_t *activeList);

void PoketchTask_Start(const PoketchTask *appTasks, uint32_t taskId, void *taskData, const void *constTaskData, uint32_t *activeList, uint32_t taskPriority);

void PoketchTask_EndTask(uint32_t *activeList, PoketchTaskManager *task);

void *PoketchTask_GetTaskData(PoketchTaskManager *taskMan);

const void *PoketchTask_GetConstTaskData(PoketchTaskManager *taskMan);

void *PoketchTask_GetExtraData(PoketchTaskManager *taskMan);

uint32_t PoketchTask_GetState(PoketchTaskManager *taskMan);

void PoketchTask_IncrementState(PoketchTaskManager *taskMan);

void PoketchTask_SetState(PoketchTaskManager *taskMan, uint32_t state);

void PoketchTask_UpdateTilemap2x2(uint16_t *tileBuffer, uint32_t x, uint32_t y, uint32_t bufferWidth, uint32_t tileIdx, uint32_t tilesetWidth,
                                  uint32_t palette);

void PoketchTask_MapToActivePaletteFromLuminance(uint16_t *rawData, uint32_t numPaletteEntries);

void PoketchTask_FillPaletteFromActivePaletteSlot(uint32_t slot, uint32_t offset);

void PoketchTask_LoadPokemonIconLuminancePalette(uint32_t offset);

void PoketchTask_LoadPokemonIcons(uint32_t offset, const uint32_t *iconIdxList, uint32_t numIcons, bool isLarge);

void Poketch_ShowUnusedDummyText(BgConfig *bgConfig, uint32_t number, uint32_t bgLayer);

#endif // POKEPLATINUM_POKETCH_TASK_H
