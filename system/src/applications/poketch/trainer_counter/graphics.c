#include "applications/poketch/trainer_counter/graphics.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "pokemon_icon.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"

static void EndTask(PoketchTaskManager *taskMan);

static void Task_DrawBackground(SysTask *task, void *taskMan);

static void Task_FreeBackground(SysTask *task, void *taskMan);

static void Task_RefreshActiveChain(SysTask *task, void *taskMan);

static void Task_PlayCry(SysTask *task, void *taskMan);

static void SetupSprites(TrainerCounterGraphics *graphics, const TrainerCounterData *chainData);

static void UnloadSprites(TrainerCounterGraphics *graphics);

static void UpdateChainCountDigits(PoketchAnimation_AnimatedSpriteData **sprites, uint32_t chainLength);

bool PoketchTrainerCounterGraphics_New(TrainerCounterGraphics **dest, const TrainerCounterData *chainData, BgConfig *bgConfig) {
    TrainerCounterGraphics *graphics = Heap_Alloc(sizeof(TrainerCounterGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTask, TRAINER_COUNTER_TASK_SLOTS);
        graphics->chainData = chainData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        *dest = graphics;

        return true;
    }

    return false;
}

void PoketchTrainerCounterGraphics_Free(TrainerCounterGraphics *graphics) {
    if (graphics != NULL) {
        Heap_Free(graphics);
    }
}

static const PoketchTask sTrainerCounterTasks[] = {
    {TRAINER_COUNTER_GRAPHICS_INIT, Task_DrawBackground, 0},
    {TRAINER_COUNTER_GRAPHICS_FREE, Task_FreeBackground, 0},
    {TRAINER_COUNTER_GRAPHICS_REFRESH, Task_RefreshActiveChain, 0},
    {TRAINER_COUNTER_GRAPHICS_PLAY_CRY, Task_PlayCry, 0},
    {0}
};

void PoketchTrainerCounterGraphics_StartTask(TrainerCounterGraphics *graphics, enum TrainerCounterGraphicsTask taskID) {
    PoketchTask_Start(sTrainerCounterTasks, taskID, graphics, graphics->chainData, graphics->activeTask, 2);
}

bool PoketchTrainerCounterGraphics_TaskIsNotActive(TrainerCounterGraphics *graphics, enum TrainerCounterGraphicsTask taskID) {
    return PoketchTask_TaskIsNotActive(graphics->activeTask, taskID);
}

bool PoketchTrainerCounterGraphics_NoActiveTasks(TrainerCounterGraphics *graphics) {
    return PoketchTask_NoActiveTasks(graphics->activeTask);
}

static void EndTask(PoketchTaskManager *taskMan) {
    TrainerCounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTask, taskMan);
}

static void Task_DrawBackground(SysTask *task, void *taskMan) {
    static const BgTemplate bgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x7800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = false,
    };
    TrainerCounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const TrainerCounterData *chainData = PoketchTask_GetConstTaskData(taskMan);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &bgTemplate, BG_TYPE_STATIC);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, trainer_counter_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, true);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, trainer_counter_NSCR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, true);

    PoketchGraphics_LoadActivePalette(0, 0);
    SetupSprites(graphics, chainData);

    GXSDispCnt dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2);
    EndTask(taskMan);
}

static void Task_FreeBackground(SysTask *task, void *taskMan) {
    TrainerCounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    UnloadSprites(graphics);
    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

static void Task_RefreshActiveChain(SysTask *task, void *taskMan) {
    TrainerCounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const TrainerCounterData *chainData = PoketchTask_GetConstTaskData(taskMan);

    if (chainData->activeSpecies) {
        uint32_t spriteIdx = PokeIconSpriteIndex(chainData->activeSpecies, false, 0);

        PoketchTask_LoadPokemonIcons(graphics->monIconTileOffset, &spriteIdx, 1, true);
        PoketchAnimation_SetCParam(graphics->sprites[0], 1 + PokeIconPaletteIndex(chainData->activeSpecies, 0, false));
        UpdateChainCountDigits(&graphics->sprites[NUM_POKE_ICONS], chainData->activeChain);
    } else {
        PoketchAnimation_HideSprite(graphics->sprites[0], true);

        for (int i = 0; i < DIGITS_PER_CHAIN; i++) {
            PoketchAnimation_HideSprite(graphics->sprites[NUM_POKE_ICONS + i], true);
        }
    }

    EndTask(taskMan);
}

static void Task_PlayCry(SysTask *task, void *taskMan) {
    TrainerCounterGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const TrainerCounterData *chainData = PoketchTask_GetConstTaskData(taskMan);
    int cryState = PoketchTask_GetState(taskMan);

    switch (cryState) {
        case 0:
            graphics->cryingIcon = graphics->sprites[1 + chainData->pressedIcon];
            PoketchAnimation_GetSpritePosition(graphics->cryingIcon, &graphics->cryingIconX, &graphics->cryingIconY);

            PoketchSystem_PlayCry(chainData->bestChainSpecies[chainData->pressedIcon], 0);
            PoketchAnimation_UpdateAnimationIdx(graphics->cryingIcon, 6);
            PoketchTask_IncrementState(taskMan);
            cryState++;
        default: {
            float offset;

            int jumpProgress = (int32_t) (180.0f / 16.0f * cryState + 0.5f);
            offset = CalcSineDegrees(jumpProgress) * 24;
            PoketchAnimation_SetSpritePosition(graphics->cryingIcon, graphics->cryingIconX, graphics->cryingIconY - offset);
        }
            PoketchTask_IncrementState(taskMan);
            break;
        case 16:
            PoketchAnimation_SetSpritePosition(graphics->cryingIcon, graphics->cryingIconX, graphics->cryingIconY);
            PoketchAnimation_UpdateAnimationIdx(graphics->cryingIcon, 4);
            EndTask(taskMan);
            break;
    }
}

static void SetupSprites(TrainerCounterGraphics *graphics, const TrainerCounterData *chainData) {
    static const PoketchAnimation_AnimationData animData[] = {
        {
            .translation = {96, 32},
            .animIdx = 4,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 10,
            .hasAffineTransform = true,
        },
        {
            .translation = {112, 80},
            .animIdx = 4,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = true,
        },
        {
            .translation = {176, 96},
            .animIdx = 4,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 1,
            .hasAffineTransform = true,
        },
        {
            .translation = {48, 104},
            .animIdx = 4,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 2,
            .hasAffineTransform = true,
        },
        {
            .translation = {144, 40},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {144 + 8, 40},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {144 + 8 * 2, 40},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {100, 144},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {100 + 8, 144},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {100 + 8 * 2, 144},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {164, 160},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {164 + 8, 160},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {164 + 8 * 2, 160},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {36, 168},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {36 + 8, 168},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
        {
            .translation = {36 + 8 * 2, 168},
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = false,
        },
    };

    PoketchAnimation_LoadSpriteFromNARC(&graphics->monData, NARC_INDEX_GRAPHIC__POKETCH, poke_icon_cell_NCER_lz, poke_icon_anim_NANR_lz);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->digitData, NARC_INDEX_GRAPHIC__POKETCH, trainer_counter_cell_NCER_lz, trainer_counter_anim_NANR_lz);

    uint32_t digitTileCount = Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, trainer_counter_NCGR_lz, 0, 0, true);
    digitTileCount /= TILE_SIZE_4BPP;
    graphics->monIconTileOffset = digitTileCount;

    enum Species chainMons[NUM_POKE_ICONS];
    chainMons[0] = chainData->activeSpecies;

    int i, digit, index;
    for (i = 0; i < NUM_RADAR_RECORDS; i++) {
        chainMons[1 + i] = chainData->bestChainSpecies[i];
    }

    for (i = 0; i < NUM_POKE_ICONS; i++) {
        graphics->spriteIndices[i] = PokeIconSpriteIndex(chainMons[i] ? chainMons[i] : 1, false, 0);
    }

    PoketchTask_LoadPokemonIcons(digitTileCount, graphics->spriteIndices, NELEMS(graphics->spriteIndices), true);
    PoketchTask_LoadPokemonIconLuminancePalette(1);

    for (i = 0; i < NUM_SPRITES; i++) {
        graphics->sprites[i] = NULL;
    }

    for (i = 0; i < NUM_POKE_ICONS; i++) {
        graphics->sprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData[i], &graphics->monData);
        PoketchAnimation_SetSpriteCharNo(graphics->sprites[i], digitTileCount + i * 32);

        for (digit = 0; digit < DIGITS_PER_CHAIN; digit++) {
            index = NUM_POKE_ICONS + i * DIGITS_PER_CHAIN + digit;
            graphics->sprites[index] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData[index], &graphics->digitData);
        }

        if (chainMons[i] == SPECIES_NONE) {
            PoketchAnimation_HideSprite(graphics->sprites[i], true);

            for (digit = 0; digit < DIGITS_PER_CHAIN; digit++) {
                index = NUM_POKE_ICONS + i * DIGITS_PER_CHAIN + digit;
                PoketchAnimation_HideSprite(graphics->sprites[index], true);
            }
        } else {
            PoketchAnimation_SetCParam(graphics->sprites[i], 1 + PokeIconPaletteIndex(chainMons[i], 0, false));
            UpdateChainCountDigits(&graphics->sprites[NUM_POKE_ICONS + i * DIGITS_PER_CHAIN], (i == 0) ? chainData->activeChain : chainData->bestChains[i - 1]);
        }
    }
}

static void UnloadSprites(TrainerCounterGraphics *graphics) {
    for (int i = 0; i < NUM_SPRITES; i++) {
        if (graphics->sprites[i]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->sprites[i]);
            graphics->sprites[i] = NULL;
        }
    }

    PoketchAnimation_FreeSpriteData(&graphics->monData);
    PoketchAnimation_FreeSpriteData(&graphics->digitData);
}

static void UpdateChainCountDigits(PoketchAnimation_AnimatedSpriteData **sprites, uint32_t chainLength) {
    int digit;
    bool numberStarted = false;

    if (chainLength > 999) {
        chainLength = 999;
    }

    for (int i = 0, divisor = 100; i < DIGITS_PER_CHAIN; i++, divisor /= 10) {
        digit = chainLength / divisor;

        if (numberStarted == true || digit != 0 || i == 2) {
            PoketchAnimation_UpdateAnimationIdx(*sprites, digit);
            numberStarted = true;
        } else {
            PoketchAnimation_HideSprite(*sprites, true);
        }

        chainLength -= (digit * divisor);
        sprites++;
    }
}
