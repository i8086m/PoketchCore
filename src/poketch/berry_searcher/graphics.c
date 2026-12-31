#include "poketch/berry_searcher/graphics.h"

#include "nitro/nitro.h"

#include "poketch/poketch_animation.h"
#include "poketch/poketch_graphics.h"
#include "poketch/poketch_map.h"
#include "poketch/poketch_system.h"
#include "poketch/poketch_task.h"

#include "platinum/bg_window.h"
#include "platinum/graphics.h"
#include "platinum/graphics.h"

#include "platinum/heap.h"
#include "platinum/message.h"
#include "platinum/string_gf.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/text.h"

#include "graphics/poketch.naix"
#include "platinum/enums/text_banks.h"

#define ANIM_INDEX_CURSOR          0
#define ANIM_INDEX_BERRY           7
#define ANIM_INDEX_HIDDEN_LOCATION 14

static void AddMapLegend(BerrySearcherGraphics *graphics, uint32_t tileOffset);

static void EndTask(PoketchTaskManager *taskMan);

static void Task_DrawBackground(SysTask *task, void *taskMan);

static void Task_FreeBackground(SysTask *task, void *taskMan);

static void Task_RefreshMap(SysTask *task, void *taskMan);

static void Task_UpdatePlayerPosition(SysTask *task, void *taskData);

static void SetupSprites(BerrySearcherGraphics *graphics);

static void UnloadSprites(BerrySearcherGraphics *graphics);

static void SetBerryPositions(BerrySearcherGraphics *graphics);

bool PoketchBerrySearcherGraphics_New(BerrySearcherGraphics **dest, const BerrySearcherData *mapData, BgConfig *bgConfig) {
    BerrySearcherGraphics *graphics = Heap_Alloc(sizeof(BerrySearcherGraphics));

    if (graphics != nullptr) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, BERRY_SEARCHER_TASK_SLOTS);
        graphics->mapData = mapData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        graphics->unused = mapData->unused;
        *dest = graphics;
        return true;
    }

    return false;
}

void PoketchBerrySearcherGraphics_Free(BerrySearcherGraphics *graphics) {
    if (graphics != nullptr) {
        Heap_Free(graphics);
    }
}

static const PoketchTask sBerrySearcherTasks[] = {
    {BERRY_SEARCHER_GRAPHICS_INIT, Task_DrawBackground, 0},
    {BERRY_SEARCHER_GRAPHICS_FREE, Task_FreeBackground, 0},
    {BERRY_SEARCHER_GRAPHICS_REFRESH, Task_RefreshMap, 0},
    {0}
};

void PoketchBerrySearcherGraphics_StartTask(BerrySearcherGraphics *graphics, enum BerrySearcherGraphicsTask taskID) {
    PoketchTask_Start(sBerrySearcherTasks, taskID, graphics, graphics->mapData, graphics->activeTasks, 2);
}

bool PoketchBerrySearcherGraphics_TaskIsNotActive(BerrySearcherGraphics *graphics, enum BerrySearcherGraphicsTask taskID) {
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

bool PoketchBerrySearcherGraphics_NoActiveTasks(BerrySearcherGraphics *graphics) {
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

static void EndTask(PoketchTaskManager *taskMan) {
    BerrySearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

static void Task_DrawBackground(SysTask *task, void *taskMan) {
    static const BgTemplate bgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x7000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = true,
    };

    BerrySearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    G2S_SetBGMosaicSize(0, 0);
    G2S_SetOBJMosaicSize(0, 0);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &bgTemplate, BG_TYPE_STATIC);

    uint32_t tileCount = Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, map_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, true);
    tileCount /= TILE_SIZE_4BPP;

    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, berry_searcher_NSCR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, true);

    PoketchGraphics_LoadActivePalette(0, 0);
    AddMapLegend(graphics, tileCount);

    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    GXSDispCnt dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2);

    SetupSprites(graphics);
    EndTask(taskMan);
}

static void AddMapLegend(BerrySearcherGraphics *graphics, uint32_t tileOffset) {
    String *title = MessageBank_GetNewStringFromNARC(NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_POKETCH_BERRY_SEARCHER, 0);

    if (title) {
        Window window;
        Window_Add(graphics->bgConfig, &window, BG_LAYER_SUB_2, 18, 20, 8, 2, 0, tileOffset);
        Window_FillTilemap(&window, 4);
        Text_AddPrinterWithParamsAndColor(&window, FONT_SYSTEM, title, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 8, 4), nullptr);
        Window_PutToTilemap(&window);
        Window_LoadTiles(&window);
        Window_Remove(&window);
        String_Free(title);
    }
}

static void Task_FreeBackground(SysTask *task, void *taskMan) {
    BerrySearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
        case 0:
            graphics->killRefreshTask = true;
            PoketchTask_IncrementState(taskMan);
            break;
        case 1:
            if (PoketchBerrySearcherGraphics_TaskIsNotActive(graphics, BERRY_SEARCHER_GRAPHICS_REFRESH)) {
                UnloadSprites(graphics);
                G2S_SetBGMosaicSize(0, 0);
                G2S_SetOBJMosaicSize(0, 0);
                Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
                EndTask(taskMan);
            }
            break;
    }
}

static void Task_RefreshMap(SysTask *task, void *taskMan) {
    BerrySearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const BerrySearcherData *mapData = PoketchTask_GetConstTaskData(taskMan);

    switch (PoketchTask_GetState(taskMan)) {
        case 0:
            graphics->mosaicSize = 6;
            graphics->mosaicProgress = 0;
            graphics->killRefreshTask = false;

            G2S_SetBGMosaicSize(graphics->mosaicSize, graphics->mosaicSize);
            G2S_SetOBJMosaicSize(graphics->mosaicSize, graphics->mosaicSize);
            PoketchSystem_PlaySoundEffect(1656);
            PoketchTask_IncrementState(taskMan);
            break;
        case 1:
            SetBerryPositions(graphics);
            PoketchTask_IncrementState(taskMan);
            break;
        case 2:
            if (graphics->killRefreshTask) {
                EndTask(taskMan);
                break;
            }

            if (++graphics->mosaicProgress >= 3) {
                graphics->mosaicProgress = 0;
                graphics->mosaicSize--;

                G2S_SetBGMosaicSize(graphics->mosaicSize, graphics->mosaicSize);
                G2S_SetOBJMosaicSize(graphics->mosaicSize, graphics->mosaicSize);

                if (graphics->mosaicSize == 0) {
                    EndTask(taskMan);
                }
            }
            break;
    }
}

static void SetupSprites(BerrySearcherGraphics *graphics) {
    const BerrySearcherData *mapData = graphics->mapData;

    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, map_NCGR_lz, 0, 0, true);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->animData, NARC_INDEX_GRAPHIC__POKETCH, map_cell_NCER_lz, map_anim_NANR_lz);

    PoketchAnimation_AnimationData animData;
    animData.flip = NNS_G2D_RENDERERFLIP_NONE;
    animData.oamPriority = 2;
    animData.hasAffineTransform = false;

    uint32_t x, y;
    PoketchMap_GetPositionOnMap(mapData->playerX, mapData->playerY, &x, &y);

    animData.translation.x = (float)x;
    animData.translation.y = (float)y;
    animData.priority = 0;
    animData.animIdx = ANIM_INDEX_CURSOR;
    graphics->playerCursorSprite = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->animData);

    PoketchAnimation_SetMosaic(graphics->playerCursorSprite, true);

    animData.priority = 1;
    animData.animIdx = ANIM_INDEX_BERRY;
    animData.translation.x = 0;
    animData.translation.y = 0;

    int i;
    for (i = 0; i < MAX_MAP_BERRIES; i++) {
        graphics->berrySprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->animData);
        PoketchAnimation_SetMosaic(graphics->berrySprites[i], true);
    }

    SetBerryPositions(graphics);

    for (i = 0; i < HIDDEN_LOCATION_MAX; i++) {
        PoketchMap_GetHiddenLocationPosition(i, &x, &y);
        animData.translation.x = (float)x;
        animData.translation.y = (float)y;
        animData.priority = 2;
        animData.animIdx = ANIM_INDEX_HIDDEN_LOCATION + i;
        graphics->hiddenLocationSprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->animData);

        PoketchAnimation_SetMosaic(graphics->hiddenLocationSprites[i], true);

        if (!mapData->showHiddenLocations[i]) {
            PoketchAnimation_HideSprite(graphics->hiddenLocationSprites[i], true);
        }
    }

    graphics->updateTask = SysTask_Start(Task_UpdatePlayerPosition, graphics, 3);
}

static void SetBerryPositions(BerrySearcherGraphics *graphics) {
    int i;
    for (i = 0; i < graphics->mapData->berryCount; i++) {
        uint32_t x, y;

        PoketchMap_GetPositionOnMap(graphics->mapData->berries[i].x, graphics->mapData->berries[i].y, &x, &y);
        PoketchAnimation_SetSpritePosition(graphics->berrySprites[i], x, y);
        PoketchAnimation_HideSprite(graphics->berrySprites[i], false);
    }

    for (; i < MAX_MAP_BERRIES; i++) {
        PoketchAnimation_HideSprite(graphics->berrySprites[i], true);
    }
}

static void UnloadSprites(BerrySearcherGraphics *graphics) {
    if (graphics->updateTask) {
        SysTask_Done(graphics->updateTask);
        graphics->updateTask = nullptr;
    }

    for (int i = 0; i < HIDDEN_LOCATION_MAX; i++) {
        if (graphics->hiddenLocationSprites[i]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->hiddenLocationSprites[i]);
            graphics->hiddenLocationSprites[i] = nullptr;
        }
    }

    for (int i = 0; i < MAX_MAP_BERRIES; i++) {
        if (graphics->berrySprites[i]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->berrySprites[i]);
            graphics->berrySprites[i] = nullptr;
        }
    }

    if (graphics->playerCursorSprite) {
        PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->playerCursorSprite);
        graphics->playerCursorSprite = nullptr;
    }

    PoketchAnimation_FreeSpriteData(&graphics->animData);
}

static void Task_UpdatePlayerPosition(SysTask *task, void *taskData) {
    BerrySearcherGraphics *graphics = taskData;
    const BerrySearcherData *mapData = graphics->mapData;

    if (mapData->playerPosUpdated) {
        uint32_t x, y;

        PoketchMap_GetPositionOnMap(mapData->playerX, mapData->playerY, &x, &y);
        PoketchAnimation_SetSpritePosition(graphics->playerCursorSprite, (float)x, (float)y);
    }
}
