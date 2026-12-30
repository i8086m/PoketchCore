#include "applications/poketch/poketch_task.h"

#include <nitro.h>

#include "applications/poketch/poketch_graphics.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "pokemon_icon.h"
#include "sys_task.h"

#define RGB_TO_GREYSCALE(r, g, b) (((r * 299) + (g * 587) + (b * 114)) / 1000)

#define PLACE_DIGIT(__value, __offset)                                          \
    {                                                                           \
        uint32_t v2 = ((__value / 4) * 16) + ((__value & 3) * 2);                    \
        bgSrc[0] = v2;                                                          \
        bgSrc[1] = v2 + 1;                                                      \
        bgSrc[2] = v2 + 8;                                                      \
        bgSrc[3] = v2 + 9;                                                      \
        Bg_LoadToTilemapRect(bgConfig, bgLayer, bgSrc, 9 + __offset, 11, 2, 2); \
    }

static bool AddTaskToActiveList(uint32_t *activeList, uint32_t taskId);

static void RemoveTaskFromActiveList(uint32_t *activeList, uint32_t taskId);

void PoketchTask_InitActiveTaskList(uint32_t *activeList, uint32_t numTaskSlots) {
    activeList[NUM_SLOTS_IDX] = numTaskSlots;
    activeList[VALIDATOR_IDX] = POKETCH_TASK_LIST_VALIDATOR;

    for (uint32_t slot = 0; slot < numTaskSlots; slot++) {
        activeList[POKETCH_TASK_SLOT_BASE + slot] = POKETCH_EMPTY_TASK;
    }
}

static bool AddTaskToActiveList(uint32_t *activeList, uint32_t taskId) {
    GF_ASSERT(activeList[VALIDATOR_IDX] == POKETCH_TASK_LIST_VALIDATOR);

    for (uint32_t slot = 0; slot < activeList[NUM_SLOTS_IDX]; slot++) {
        if (activeList[POKETCH_TASK_SLOT_BASE + slot] == POKETCH_EMPTY_TASK) {
            activeList[POKETCH_TASK_SLOT_BASE + slot] = taskId;
            return true;
        }
    }

    return false;
}

static void RemoveTaskFromActiveList(uint32_t *activeList, uint32_t taskId) {
    GF_ASSERT(activeList[VALIDATOR_IDX] == POKETCH_TASK_LIST_VALIDATOR);

    for (uint32_t slot = 0; slot < activeList[NUM_SLOTS_IDX]; slot++) {
        if (activeList[POKETCH_TASK_SLOT_BASE + slot] == taskId) {
            activeList[POKETCH_TASK_SLOT_BASE + slot] = POKETCH_EMPTY_TASK;
            return;
        }
    }

    GF_ASSERT(false);
}

bool PoketchTask_TaskIsNotActive(uint32_t *activeList, uint32_t taskId) {
    for (uint32_t slot = 0; slot < activeList[NUM_SLOTS_IDX]; slot++) {
        if (activeList[POKETCH_TASK_SLOT_BASE + slot] == taskId) {
            return false;
        }
    }

    return true;
}

bool PoketchTask_NoActiveTasks(uint32_t *activeList) {
    for (uint32_t slot = 0; slot < activeList[NUM_SLOTS_IDX]; slot++) {
        if (activeList[POKETCH_TASK_SLOT_BASE + slot] != POKETCH_EMPTY_TASK) {
            return false;
        }
    }

    return true;
}

void PoketchTask_Start(const PoketchTask *appTasks, uint32_t taskId, void *taskData, const void *constTaskData, uint32_t *activeTasks, uint32_t taskPriority) {
    for (uint32_t slot = 0; appTasks[slot].taskId != POKETCH_EMPTY_TASK; slot++) {
        if (appTasks[slot].taskId == taskId) {
            uint32_t size = sizeof(PoketchTaskManager) + appTasks[slot].extraDataSize;
            PoketchTaskManager *poketchTaskMan = Heap_Alloc(size);

            if (poketchTaskMan != NULL) {
                if (appTasks[slot].extraDataSize != 0) {
                    poketchTaskMan->extraData = ((uint8_t *) poketchTaskMan) + sizeof(PoketchTaskManager);
                } else {
                    poketchTaskMan->extraData = NULL;
                }

                if (AddTaskToActiveList(activeTasks, taskId)) {
                    poketchTaskMan->taskData = taskData;
                    poketchTaskMan->poketchTaskState = 0;
                    poketchTaskMan->taskId = taskId;
                    poketchTaskMan->constTaskData = constTaskData;
                    poketchTaskMan->task = SysTask_Start(appTasks[slot].taskFunc, poketchTaskMan, taskPriority);

                    if (poketchTaskMan->task) {
                        appTasks[slot].taskFunc(poketchTaskMan->task, poketchTaskMan);
                    }
                } else {
                    Heap_Free(poketchTaskMan);
                }

                return;
            } else {
                GF_ASSERT(false);
                break;
            }
        }
    }

    GF_ASSERT(false);
}

void PoketchTask_EndTask(uint32_t *activeList, PoketchTaskManager *taskData) {
    RemoveTaskFromActiveList(activeList, taskData->taskId);

    SysTask_Done(taskData->task);
    Heap_Free(taskData);
}

void *PoketchTask_GetTaskData(PoketchTaskManager *taskMan) {
    return taskMan->taskData;
}

const void *PoketchTask_GetConstTaskData(PoketchTaskManager *taskMan) {
    return taskMan->constTaskData;
}

void *PoketchTask_GetExtraData(PoketchTaskManager *taskMan) {
    return taskMan->extraData;
}

uint32_t PoketchTask_GetState(PoketchTaskManager *taskMan) {
    return taskMan->poketchTaskState;
}

void PoketchTask_IncrementState(PoketchTaskManager *taskMan) {
    taskMan->poketchTaskState++;
}

void PoketchTask_SetState(PoketchTaskManager *taskMan, uint32_t state) {
    taskMan->poketchTaskState = state;
}

void PoketchTask_UpdateTilemap2x2(uint16_t *tileBuffer, uint32_t x, uint32_t y, uint32_t bufferWidth, uint32_t tileIdx, uint32_t tilesetWidth,
                                  uint32_t palette) {
    palette <<= 12;
    tileBuffer += ((bufferWidth * y) + x);
    tileBuffer[0] = palette | tileIdx;
    tileBuffer[1] = palette | (tileIdx + 1);
    tileBuffer[bufferWidth] = palette | (tileIdx + tilesetWidth);
    tileBuffer[bufferWidth + 1] = palette | (tileIdx + tilesetWidth + 1);
}

void PoketchTask_MapToActivePaletteFromLuminance(uint16_t *rawData, uint32_t numPaletteEntries) {
    uint16_t *activePalette = Heap_Alloc(PALETTE_SIZE_BYTES);

    if (activePalette) {
        static const uint8_t paletteEntries[] = {
            1, 8, 15, 4
        };
        uint32_t activePaletteEntrie, redData, blueData, greenData, luminance;

        PoketchGraphics_CopyActivePalette(activePalette);

        for (activePaletteEntrie = 0; activePaletteEntrie < numPaletteEntries; activePaletteEntrie++) {
            redData = (rawData[activePaletteEntrie] & GX_RGB_R_MASK) >> GX_RGB_R_SHIFT;
            blueData = (rawData[activePaletteEntrie] & GX_RGB_G_MASK) >> GX_RGB_G_SHIFT;
            greenData = (rawData[activePaletteEntrie] & GX_RGB_B_MASK) >> GX_RGB_B_SHIFT;
            luminance = RGB_TO_GREYSCALE(redData, blueData, greenData);
            luminance >>= 3;

            if (luminance > 3) {
                luminance = 3;
            }

            rawData[activePaletteEntrie] = activePalette[paletteEntries[luminance]];
        }

        Heap_Free(activePalette);
    }
}

void PoketchTask_FillPaletteFromActivePaletteSlot(uint32_t slot, uint32_t offset) {
    uint16_t *activePalette = Heap_Alloc(PALETTE_SIZE_BYTES);

    if (activePalette) {
        uint16_t *newPalette = Heap_Alloc(PALETTE_SIZE_BYTES);

        PoketchGraphics_CopyActivePalette(activePalette);

        if (newPalette) {
            int paletteSlot;

            for (paletteSlot = 0; paletteSlot < SLOTS_PER_PALETTE; paletteSlot++) {
                newPalette[paletteSlot] = activePalette[slot];
            }

            DC_FlushRange(newPalette, PALETTE_SIZE_BYTES);
            GXS_LoadOBJPltt(newPalette, PLTT_OFFSET(offset), PALETTE_SIZE_BYTES);
            Heap_Free(newPalette);
        }

        Heap_Free(activePalette);
    }
}

void PoketchTask_LoadPokemonIconLuminancePalette(uint32_t offset) {
    void *nclrBuffer;
    NNSG2dPaletteData *palette;

    nclrBuffer = Graphics_GetPlttData(NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, PokeIconPalettesFileIndex(), &palette);

    if (nclrBuffer) {
        PoketchTask_MapToActivePaletteFromLuminance(palette->pRawData, 4 * SLOTS_PER_PALETTE);
        DC_FlushRange(palette->pRawData, 4 * PALETTE_SIZE_BYTES);
        GXS_LoadOBJPltt(palette->pRawData, PLTT_OFFSET(offset), 4 * PALETTE_SIZE_BYTES);
        Heap_Free(nclrBuffer);
    }
}

void PoketchTask_LoadPokemonIcons(uint32_t offset, const uint32_t *iconIdxList, uint32_t numIcons, bool isLarge) {
    static const uint16_t iconSize[2] = {512, 1024};
    static const uint16_t readSize[2] = {640, 1152};
    uint8_t *ncgrFile = Heap_Alloc(readSize[isLarge]);

    if (ncgrFile) {
        NARC *iconNARC = NARC_ctor(NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON);

        if (iconNARC) {
            NNSG2dCharacterData *charData;

            for (uint32_t activeIcon = 0; activeIcon < numIcons; activeIcon++) {
                NARC_ReadFromMember(iconNARC, iconIdxList[activeIcon], 0, readSize[isLarge], ncgrFile);
                NNS_G2dGetUnpackedCharacterData(ncgrFile, &charData);
                DC_FlushRange(charData->pRawData, iconSize[isLarge]);
                GXS_LoadOBJ(charData->pRawData, (offset * 0x20) + (iconSize[isLarge] * activeIcon), iconSize[isLarge]);
            }

            NARC_dtor(iconNARC);
        }

        Heap_Free(ncgrFile);
    }
}

void Poketch_ShowUnusedDummyText(BgConfig *bgConfig, uint32_t number, uint32_t bgLayer) {
    uint16_t bgSrc[4];
    uint32_t tensDigit;

    PLACE_DIGIT(1, 0);
    PLACE_DIGIT(2, 2);
    PLACE_DIGIT(3, 4);

    tensDigit = number / 10;
    number -= tensDigit * 10;
    tensDigit += 4;
    number += 4;

    PLACE_DIGIT(tensDigit, 6);
    PLACE_DIGIT(number, 8);
}
