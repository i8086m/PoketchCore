#include "nitro/nitro.h"

#include "poketch/friendship_checker/graphics.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/party.h"
#include "platinum/pokemon.h"
#include "platinum/pokemon_icon.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchFriendshipChecker {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    FriendshipCheckerData friendshipCheckerData;
    FriendshipCheckerGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchFriendshipChecker;

typedef bool (*StateFunc)(PoketchFriendshipChecker *);

enum FriendshipCheckerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void FriendshipChecker_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchFriendshipChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchFriendshipChecker *appData);

static void Exit(void *appData);

static uint32_t GetFriendshipLevel(uint32_t friendship);

static void ChangeState(PoketchFriendshipChecker *appData, enum FriendshipCheckerState newState);

static void Task_Main(SysTask *task, void *appData);

static bool State_LoadApp(PoketchFriendshipChecker *appData);

static bool State_UpdateApp(PoketchFriendshipChecker *appData);

static bool State_UnloadApp(PoketchFriendshipChecker *appData);

void FriendshipChecker_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchFriendshipChecker *friendshipChecker = Heap_Alloc(sizeof(PoketchFriendshipChecker));

    if (friendshipChecker != nullptr) {
        if (Init(friendshipChecker, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, friendshipChecker, 1) != nullptr) {
                *appData = friendshipChecker;
                return true;
            }
        }

        Heap_Free(friendshipChecker);
    }

    return false;
}

static bool Init(PoketchFriendshipChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    if (PoketchFriendshipCheckerGraphics_New(&appData->graphics, &appData->friendshipCheckerData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = false;
        appData->poketchSys = poketchSys;

        Party *party = SaveData_GetParty();
        Pokemon *mon;
        int friendshipLevel;
        int slot;

        slot = 0;
        appData->friendshipCheckerData.monCount = Party_GetCurrentCount(party);

        for (int i = 0; i < appData->friendshipCheckerData.monCount; i++) {
            mon = Party_GetPokemonBySlotIndex(party, i);

            if (Pokemon_GetValue(mon, MON_DATA_IS_EGG, nullptr) == 0) {
                appData->friendshipCheckerData.party[slot].species = Pokemon_GetValue(mon, MON_DATA_SPECIES, nullptr);
                appData->friendshipCheckerData.party[slot].form = Pokemon_GetValue(mon, MON_DATA_FORM, nullptr);
                appData->friendshipCheckerData.party[slot].spriteIdx = BoxPokemon_IconSpriteIndex((const BoxPokemon *) mon);
                friendshipLevel = GetFriendshipLevel(Pokemon_GetValue(mon, MON_DATA_FRIENDSHIP, nullptr));

                switch (friendshipLevel) {
                    case 0:
                    case 1:
                    case 2:
                        appData->friendshipCheckerData.party[slot].friendship = FRIENDSHIP_HATE;
                        appData->friendshipCheckerData.party[slot].intensity = 3 - friendshipLevel;
                        break;
                    case 3:
                    default:
                        appData->friendshipCheckerData.party[slot].friendship = FRIENDSHIP_NEUTRAL;
                        appData->friendshipCheckerData.party[slot].intensity = 0;
                        break;
                    case 4:
                    case 5:
                    case 6:
                        appData->friendshipCheckerData.party[slot].friendship = FRIENDSHIP_LIKE;
                        appData->friendshipCheckerData.party[slot].intensity = -(3 - friendshipLevel);
                        break;
                }

                slot++;
            }
        }

        appData->friendshipCheckerData.monCount = slot;
        appData->friendshipCheckerData.screenHeld = false;
        appData->friendshipCheckerData.screenTapped = false;
        appData->friendshipCheckerData.touchX = 0;
        appData->friendshipCheckerData.touchY = 0;

        return true;
    }

    return false;
}

static uint32_t GetFriendshipLevel(uint32_t friendship) {
    static const uint8_t friendshipTiers[] = {
        1,
        35,
        70,
        150,
        200,
        255,
    };

    for (uint32_t i = 0; i < NELEMS(friendshipTiers); i++) {
        if (friendship < friendshipTiers[i]) {
            return i;
        }
    }

    return NELEMS(friendshipTiers);
}

static void Free(PoketchFriendshipChecker *appData) {
    PoketchFriendshipCheckerGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp,
    };

    PoketchFriendshipChecker *friendshipChecker = appData;

    if (friendshipChecker->state < NELEMS(stateFuncs)) {
        if (stateFuncs[friendshipChecker->state](friendshipChecker)) {
            PoketchSystem *ps = friendshipChecker->poketchSys;
            Free(friendshipChecker);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchFriendshipChecker *) appData)->shouldExit = true;
}

static void ChangeState(PoketchFriendshipChecker *appData, enum FriendshipCheckerState newState) {
    if (appData->shouldExit == false) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchFriendshipChecker *appData) {
    switch (appData->subState) {
        case 0:
            PoketchFriendshipCheckerGraphics_StartTask(appData->graphics, FRIENDSHIP_CHECKER_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PoketchFriendshipCheckerGraphics_TaskIsNotActive(appData->graphics, FRIENDSHIP_CHECKER_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchFriendshipChecker *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    appData->friendshipCheckerData.screenHeld = PoketchSystem_GetDisplayHeldCoords(&appData->friendshipCheckerData.touchX,
                                                                                   &appData->friendshipCheckerData.touchY);

    if (appData->friendshipCheckerData.screenHeld) {
        if (INSIDE_POKETCH_SCREEN(appData->friendshipCheckerData.touchX, appData->friendshipCheckerData.touchY)) {
            appData->friendshipCheckerData.screenTapped = TouchScreen_Tapped();
            return false;
        }

        appData->friendshipCheckerData.screenHeld = false;
    }

    appData->friendshipCheckerData.touchX = 0;
    appData->friendshipCheckerData.touchY = 0;
    appData->friendshipCheckerData.screenTapped = false;

    return false;
}

static bool State_UnloadApp(PoketchFriendshipChecker *appData) {
    switch (appData->subState) {
        case 0:
            PoketchFriendshipCheckerGraphics_StartTask(appData->graphics, FRIENDSHIP_CHECKER_GRAPHICS_FREE);
            appData->subState++;
            break;

        case 1:
            if (PoketchFriendshipCheckerGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}
