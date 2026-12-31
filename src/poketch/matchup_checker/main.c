#include "nitro/nitro.h"


#include "poketch/matchup_checker/graphics.h"
#include "poketch/poketch_button.h"
#include "poketch/poketch_system.h"
#include "platinum/daycare.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/party.h"
#include "platinum/pokemon.h"
#include "platinum/pokemon_icon.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

#include "sound/pl_sound_data.naix"

#define BUTTON_CHECK_MATCHUP    0
#define BUTTON_CHANGE_LEFT_MON  1
#define BUTTON_CHANGE_RIGHT_MON 2

typedef struct PoketchMatchupChecker {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    MatchupCheckerData matchupData;
    MatchupCheckerGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    uint16_t pressedButton;
    uint16_t buttonState;
    BoxPokemon *pokemon[MAX_PARTY_SIZE];
    BoxPokemon *boxMonPair[2];
} PoketchMatchupChecker;

typedef bool (*StateFunc)(PoketchMatchupChecker *);

enum MatchupCheckerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void MatchupChecker_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchMatchupChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchMatchupChecker *appData);

static void Exit(void *appData);

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchMatchupChecker *appData, enum MatchupCheckerState newState);

static bool State_LoadApp(PoketchMatchupChecker *appData);

static bool State_UpdateApp(PoketchMatchupChecker *appData);

static bool State_UnloadApp(PoketchMatchupChecker *appData);

static bool UpdateLeftMon(PoketchMatchupChecker *appData);

static bool UpdateRightMon(PoketchMatchupChecker *appData);

void MatchupChecker_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchMatchupChecker *matchupChecker = Heap_Alloc(sizeof(PoketchMatchupChecker));

    if (matchupChecker != nullptr) {
        if (Init(matchupChecker, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, matchupChecker, 1) != nullptr) {
                *appData = matchupChecker;
                return true;
            }
        }

        Heap_Free(matchupChecker);
    }

    return false;
}

static bool Init(PoketchMatchupChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    Party *party = SaveData_GetParty();
    int nonEggMon = 0;

    appData->matchupData.partySize = Party_GetCurrentCount(party);

    for (int i = 0; i < appData->matchupData.partySize; i++) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(party, i);

        if (Pokemon_GetValue(mon, MON_DATA_IS_EGG, nullptr)) {
            continue;
        }

        appData->matchupData.spriteIndices[nonEggMon] = BoxPokemon_IconSpriteIndex((const BoxPokemon *) mon);
        appData->matchupData.species[nonEggMon] = Pokemon_GetValue(mon, MON_DATA_SPECIES, nullptr);
        appData->matchupData.forms[nonEggMon] = Pokemon_GetValue(mon, MON_DATA_FORM, nullptr);
        appData->pokemon[nonEggMon] = (BoxPokemon *) mon;
        nonEggMon++;
    }

    appData->matchupData.partySize = nonEggMon;
    appData->matchupData.leftMonIdx = 0;
    appData->matchupData.rightMonIdx = appData->matchupData.partySize > 1 ? 1 : 0;

    if (PoketchMatchupCheckerGraphics_New(&appData->graphics, &appData->matchupData, bgConfig)) {
        static const TouchScreenRect sHitboxes[] = {
            [BUTTON_CHECK_MATCHUP] = {.rect = {.top = 128, .bottom = 168, .left = 92, .right = 132}},
            [BUTTON_CHANGE_LEFT_MON] = {.rect = {.top = 130, .bottom = 164, .left = 24, .right = 72}},
            [BUTTON_CHANGE_RIGHT_MON] = {.rect = {.top = 130, .bottom = 164, .left = 152, .right = 200}}
        };

        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->buttonManager = PoketchButtonManager_New(sHitboxes, NELEMS(sHitboxes), ButtonCallback, appData);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void Free(PoketchMatchupChecker *appData) {
    PoketchButtonManager_Free(appData->buttonManager);
    PoketchMatchupCheckerGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void ButtonCallback(uint32_t buttonID, uint32_t buttonState, uint32_t touchState, void *appData) {
    PoketchMatchupChecker *matchupChecker = appData;

    matchupChecker->pressedButton = buttonID;
    matchupChecker->buttonState = buttonState;
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp,
    };

    PoketchMatchupChecker *matchupChecker = appData;

    if (matchupChecker->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(matchupChecker->poketchSys, matchupChecker->buttonManager);

        if (stateFuncs[matchupChecker->state](matchupChecker)) {
            PoketchSystem *ps = matchupChecker->poketchSys;
            Free(matchupChecker);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchMatchupChecker *) appData)->shouldExit = true;
}

static void ChangeState(PoketchMatchupChecker *appData, enum MatchupCheckerState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchMatchupChecker *appData) {
    switch (appData->subState) {
        case 0:
            PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchMatchupCheckerGraphics_TaskIsNotActive(appData->graphics, MATCHUP_CHECKER_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchMatchupChecker *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    switch (appData->subState) {
        case 0:
            if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
                switch (appData->pressedButton) {
                    case BUTTON_CHANGE_LEFT_MON:
                        if (UpdateLeftMon(appData)) {
                            PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_UPDATE_LEFT);
                            appData->subState = 1;
                        }
                        break;
                    case BUTTON_CHANGE_RIGHT_MON:
                        if (UpdateRightMon(appData)) {
                            PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_UPDATE_RIGHT);
                            appData->subState = 1;
                        }
                        break;
                    case BUTTON_CHECK_MATCHUP:
                        if (appData->matchupData.partySize > 1) {
                            PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_PRESS_BUTTON);
                            appData->subState = 2;
                        } else {
                            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                        }
                        break;
                }

                appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            }
            break;
        case 1:
            if (PoketchMatchupCheckerGraphics_NoActiveTasks(appData->graphics)) {
                appData->subState = 0;
            }
            break;
        case 2:
            if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
                PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_RELEASE_BUTTON);
                appData->subState = 0;
                break;
            }

            if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
                appData->boxMonPair[0] = appData->pokemon[appData->matchupData.leftMonIdx];
                appData->boxMonPair[1] = appData->pokemon[appData->matchupData.rightMonIdx];
                appData->matchupData.compatibility = BoxMon_GetPairDaycareCompatibilityLevel(appData->boxMonPair);
                PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_RELEASE_BUTTON);
                PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_CHECK_MATCHUP);
                appData->subState++;
            }
            break;
        case 3:
            if (PoketchMatchupCheckerGraphics_TaskIsNotActive(appData->graphics, MATCHUP_CHECKER_GRAPHICS_CHECK_MATCHUP)) {
                appData->subState = 0;
            }
    }

    return false;
}

static bool UpdateLeftMon(PoketchMatchupChecker *appData) {
    if (appData->matchupData.partySize > 2) {
        do {
            if (++appData->matchupData.leftMonIdx >= appData->matchupData.partySize) {
                appData->matchupData.leftMonIdx = 0;
            }
        } while (appData->matchupData.leftMonIdx == appData->matchupData.rightMonIdx);

        return true;
    }

    return false;
}

static bool UpdateRightMon(PoketchMatchupChecker *appData) {
    if (appData->matchupData.partySize > 2) {
        do {
            if (++appData->matchupData.rightMonIdx >= appData->matchupData.partySize) {
                appData->matchupData.rightMonIdx = 0;
            }
        } while (appData->matchupData.rightMonIdx == appData->matchupData.leftMonIdx);

        return true;
    }

    return false;
}

static bool State_UnloadApp(PoketchMatchupChecker *appData) {
    switch (appData->subState) {
        case 0:
            PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PoketchMatchupCheckerGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}
