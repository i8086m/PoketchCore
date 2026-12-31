#include "poketch/move_tester/graphics.h"

#include "nitro/vec_math.h"
#include "nitro/nitro.h"

#include "platinum/narc.h"
#include "platinum/enums/pokemon_types.h"

#include "poketch/poketch_animation.h"
#include "poketch/poketch_graphics.h"
#include "poketch/poketch_system.h"
#include "poketch/poketch_task.h"

#include "platinum/bg_window.h"
#include "platinum/font.h"
#include "platinum/graphics.h"
#include "platinum/heap.h"
#include "platinum/message.h"
#include "platinum/string_gf.h"
#include "platinum/sys_task_manager.h"
#include "platinum/text.h"
#include "platinum/enums/text_banks.h"

#include "graphics/poketch.naix"
#include "sound/pl_sound_data.naix"
#include "text/bank/poketch_move_tester.h"

static const PoketchAnimation_AnimationData sPoketchMoveTester_AnimDataButtons[] = {
    {
        .translation = {28, 128},
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    },
    {
        .translation = {116, 128},
        .animIdx = 2,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    },
    {
        .translation = {108, 40},
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    },
    {
        .translation = {196, 40},
        .animIdx = 2,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    },
    {
        .translation = {108, 72},
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    },
    {
        .translation = {196, 72},
        .animIdx = 2,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    }
};

static const PoketchAnimation_AnimationData sPoketchMoveTester_AnimDataExclamation = {
    .translation = {44, 48},
    .animIdx = 5,
    .flip = NNS_G2D_RENDERERFLIP_NONE,
    .oamPriority = 2,
    .priority = 0,
    .hasAffineTransform = 0,
};

static const BgTemplate sMoveTesterBgTemplate = {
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
    .mosaic = false,
};

static void SetupSprites(PoketchMoveTesterGraphics *graphics);

static void UnloadSprites(PoketchMoveTesterGraphics *graphics);

static void AddWindows(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData, uint32_t baseTile);

static void RemoveWindows(PoketchMoveTesterGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);

static void Task_DrawAppScreen(SysTask *task, void *taskMan);

static void Task_FreeWindowsAndBG(SysTask *task, void *taskMan);

static void Task_ButtonPressed(SysTask *task, void *taskMan);

static void Task_ButtonReleased(SysTask *task, void *taskMan);

static void Task_UpdateGraphics(SysTask *task, void *taskMan);

static void UpdateGraphics(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData);

static void AddTypeText(PoketchMoveTesterGraphics *graphics, Window *window, enum PokemonType type);

static void AddEffectivenessText(PoketchMoveTesterGraphics *graphics, Window *window, uint32_t exclamCount);

static void DisplayExclamation(PoketchMoveTesterGraphics *graphics, uint32_t exclamCount);

bool PoketchMoveTesterGraphics_New(PoketchMoveTesterGraphics **dest, const MoveTesterData *moveTesterData, BgConfig *bgConfig) {
    PoketchMoveTesterGraphics *graphics = Heap_Alloc(sizeof(PoketchMoveTesterGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, MOVE_TESTER_TASK_SLOTS);
        graphics->moveTesterData = moveTesterData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        graphics->msgLoaderTypes = MessageLoader_Init(NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_POKEMON_TYPE_NAMES);
        graphics->msgLoaderEffectiveness = MessageLoader_Init(NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_POKETCH_MOVE_TESTER);
        graphics->string = String_Init(128); // Possibly TRAINER_NAME_LEN + 1
        SetupSprites(graphics);
        *dest = graphics;

        return true;
    }

    return false;
}

static void SetupSprites(PoketchMoveTesterGraphics *graphics) {
    int index;

    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, move_tester_NCGR_lz, 0, 0, true);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->spriteData, NARC_INDEX_GRAPHIC__POKETCH, move_tester_cell_NCER_lz, move_tester_anim_NANR_lz);

    for (index = 0; index < 6; index++) {
        graphics->animSpriteData[index] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &sPoketchMoveTester_AnimDataButtons[index],
                                                                                  &graphics->spriteData);
    }

    for (index = 0; index < 5; index++) {
        graphics->exclamSprites[index] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &sPoketchMoveTester_AnimDataExclamation,
                                                                                 &graphics->spriteData);
        PoketchAnimation_SetSpritePosition(graphics->exclamSprites[index], (float) (44 + 8 * index), 48);
    }
}

static void UnloadSprites(PoketchMoveTesterGraphics *graphics) {
    int index;

    for (index = 0; index < 6; index++) {
        if (graphics->animSpriteData[index]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->animSpriteData[index]);
        }
    }

    for (index = 0; index < 5; index++) {
        if (graphics->exclamSprites[index]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->exclamSprites[index]);
        }
    }

    PoketchAnimation_FreeSpriteData(&graphics->spriteData);
}

void PoketchMoveTesterGraphics_Free(PoketchMoveTesterGraphics *graphics) {
    if (graphics != NULL) {
        String_Free(graphics->string);
        MessageLoader_Free(graphics->msgLoaderTypes);
        MessageLoader_Free(graphics->msgLoaderEffectiveness);
        UnloadSprites(graphics);
        Heap_Free(graphics);
    }
}

static const PoketchTask sMoveTesterTasks[] = {
    {MOVE_TESTER_GRAPHICS_INIT, Task_DrawAppScreen, 0},
    {MOVE_TESTER_GRAPHICS_FREE, Task_FreeWindowsAndBG, 0},
    {MOVE_TESTER_GRAPHICS_BUTTON_PRESSED, Task_ButtonPressed, 0},
    {MOVE_TESTER_GRAPHICS_BUTTON_RELEASED, Task_ButtonReleased, 0},
    {MOVE_TESTER_GRAPHICS_UPDATE, Task_UpdateGraphics, 0},
    {0}
};

void PoketchMoveTesterGraphics_StartTask(PoketchMoveTesterGraphics *graphics, enum MoveTesterGraphicsTask taskID) {
    PoketchTask_Start(sMoveTesterTasks, taskID, graphics, graphics->moveTesterData, graphics->activeTasks, 2);
}

bool PoketchMoveTesterGraphics_TaskIsNotActive(PoketchMoveTesterGraphics *graphics, enum MoveTesterGraphicsTask taskID) {
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

bool PoketchMoveTesterGraphics_NoActiveTasks(PoketchMoveTesterGraphics *graphics) {
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

static void EndTask(PoketchTaskManager *taskMan) {
    PoketchMoveTesterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

static void Task_DrawAppScreen(SysTask *task, void *taskMan) {
    GXSDispCnt dispCnt;
    PoketchMoveTesterGraphics *graphics;
    const MoveTesterData *moveTesterData;
    void *unused;
    NNSG2dPaletteData *paletteData;
    uint32_t tileSize;

    graphics = PoketchTask_GetTaskData(taskMan);
    moveTesterData = PoketchTask_GetConstTaskData(taskMan);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &sMoveTesterBgTemplate, BG_TYPE_STATIC);

    tileSize = Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, move_tester_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, true);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, move_tester_NSCR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, true);
    PoketchGraphics_LoadActivePalette(0, 0);

    tileSize /= 0x20;
    AddWindows(graphics, moveTesterData, tileSize);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2);

    EndTask(taskMan);
}

static void AddWindows(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData, uint32_t baseTile) {
    Window_Add(graphics->bgConfig, &(graphics->windowAttackType), BG_LAYER_SUB_2, 6, 15, 6, 2, 0, baseTile);
    baseTile += 12;

    Window_Add(graphics->bgConfig, &(graphics->windowDefenderType1), BG_LAYER_SUB_2, 16, 4, 6, 2, 0, baseTile);
    baseTile += 12;

    Window_Add(graphics->bgConfig, &(graphics->windowDefenderType2), BG_LAYER_SUB_2, 16, 8, 6, 2, 0, baseTile);
    baseTile += 12;

    Window_Add(graphics->bgConfig, &(graphics->windowExclamations), BG_LAYER_SUB_2, 3, 19, 22, 2, 0, baseTile);

    Window_PutToTilemap(&graphics->windowAttackType);
    Window_PutToTilemap(&graphics->windowDefenderType1);
    Window_PutToTilemap(&graphics->windowDefenderType2);
    Window_PutToTilemap(&graphics->windowExclamations);

    UpdateGraphics(graphics, moveTesterData);
}

static void RemoveWindows(PoketchMoveTesterGraphics *graphics) {
    Window_Remove(&graphics->windowAttackType);
    Window_Remove(&graphics->windowDefenderType1);
    Window_Remove(&graphics->windowDefenderType2);
    Window_Remove(&graphics->windowExclamations);
}

static void Task_FreeWindowsAndBG(SysTask *task, void *taskMan) {
    PoketchMoveTesterGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    RemoveWindows(graphics);
    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

static void Task_ButtonPressed(SysTask *task, void *taskMan) {
    PoketchMoveTesterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const MoveTesterData *moveTesterData = PoketchTask_GetConstTaskData(taskMan);
    uint32_t animIdx = (moveTesterData->lastButtonPressed & 1) ? 3 : 1;

    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[moveTesterData->lastButtonPressed], animIdx);
    PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
    EndTask(taskMan);
}

static void Task_ButtonReleased(SysTask *task, void *taskMan) {
    PoketchMoveTesterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const MoveTesterData *moveTesterData = PoketchTask_GetConstTaskData(taskMan);
    uint32_t animIdx = (moveTesterData->lastButtonPressed & 1) ? 2 : 0;

    PoketchAnimation_UpdateAnimationIdx(graphics->animSpriteData[moveTesterData->lastButtonPressed], animIdx);
    EndTask(taskMan);
}

static void Task_UpdateGraphics(SysTask *task, void *taskMan) {
    PoketchMoveTesterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const MoveTesterData *moveTesterData = PoketchTask_GetConstTaskData(taskMan);

    UpdateGraphics(graphics, moveTesterData);
    EndTask(taskMan);
}

static void UpdateGraphics(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData) {
    AddTypeText(graphics, &graphics->windowAttackType, moveTesterData->attackType);
    AddTypeText(graphics, &graphics->windowDefenderType1, moveTesterData->defenderType1);
    AddTypeText(graphics, &graphics->windowDefenderType2, moveTesterData->defenderType2);
    AddEffectivenessText(graphics, &graphics->windowExclamations, moveTesterData->exclamCount);
    DisplayExclamation(graphics, moveTesterData->exclamCount);
}

static void AddTypeText(PoketchMoveTesterGraphics *graphics, Window *window, enum PokemonType type) {
    uint32_t stringWidth;

    Window_FillTilemap(window, 4);

    if (type == MOVE_TESTER_NONE_SELECTED) {
        MessageLoader_GetString(graphics->msgLoaderEffectiveness, MoveTester_Text_None, graphics->string);
    } else {
        MessageLoader_GetString(graphics->msgLoaderTypes, type, graphics->string);
    }

    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, graphics->string, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, graphics->string, ((6 * 8) - stringWidth) / 2, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 8, 4), NULL);
    Window_LoadTiles(window);
}

static void AddEffectivenessText(PoketchMoveTesterGraphics *graphics, Window *window, uint32_t exclamCount) {
    Window_FillTilemap(window, 4);
    MessageLoader_GetString(graphics->msgLoaderEffectiveness, exclamCount, graphics->string);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, graphics->string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 8, 4), NULL);
    Window_LoadTiles(window);
}

static void DisplayExclamation(PoketchMoveTesterGraphics *graphics, uint32_t exclamCount) {
    uint32_t index;

    for (index = 0; index < exclamCount; index++) {
        PoketchAnimation_UpdateAnimationIdx(graphics->exclamSprites[index], 4);
    }

    for (; index < 5; index++) {
        PoketchAnimation_UpdateAnimationIdx(graphics->exclamSprites[index], 5);
    }
}
