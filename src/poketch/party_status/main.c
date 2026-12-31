#include "nitro/nitro.h"

#include "poketch/party_status/graphics.h"
#include "poketch/poketch_system.h"

#include "platinum/bg_window.h"
#include "platinum/heap.h"
#include "platinum/party.h"
#include "platinum/pokemon.h"
#include "platinum/pokemon_icon.h"
#include "platinum/sys_task.h"
#include "platinum/sys_task_manager.h"
#include "platinum/touch_screen.h"

typedef struct PoketchPartyStatus {
    uint8_t state;
    uint8_t subState;
    uint8_t shouldExit;
    PartyStatus partyData;
    PartyStatusGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchPartyStatus;

typedef bool (*StateFunc)(PoketchPartyStatus *);

enum PartyStatusState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

void PartyStatus_NitroStaticInit(void);

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static bool Init(PoketchPartyStatus *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID);

static void Free(PoketchPartyStatus *appData);

static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);

static void ChangeState(PoketchPartyStatus *appData, uint32_t newState);

static bool State_LoadApp(PoketchPartyStatus *appData);

static bool State_UpdateApp(PoketchPartyStatus *appData);

static bool State_UnloadApp(PoketchPartyStatus *appData);

static void GetPartyMonInfo(PartyStatus *data, Party *playerParty);

void PartyStatus_NitroStaticInit(void) {
    PoketchSystem_SetAppFunctions(New, Exit);
}

static bool New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    PoketchPartyStatus *partyStatus = Heap_Alloc(sizeof(PoketchPartyStatus));

    if (partyStatus != nullptr) {
        if (Init(partyStatus, poketchSys, bgConfig, appID)
            && SysTask_Start(Task_Main, partyStatus, 1) != nullptr) {
            *appData = partyStatus;
            return true;
        }

        Heap_Free(partyStatus);
    }

    return false;
}

static bool Init(PoketchPartyStatus *partyStatus, PoketchSystem *poketchSys, BgConfig *bgConfig, uint32_t appID) {
    if (PartyStatusGraphics_New(&partyStatus->graphics, &partyStatus->partyData, bgConfig)) {
        partyStatus->state = STATE_LOAD_APP;
        partyStatus->subState = 0;
        partyStatus->shouldExit = false;

        GetPartyMonInfo(&partyStatus->partyData, SaveData_GetParty());

        partyStatus->partyData.screenTouched = false;
        partyStatus->partyData.screenTapped = false;
        partyStatus->partyData.touchX = 0;
        partyStatus->partyData.touchY = 0;
        partyStatus->poketchSys = poketchSys;

        return true;
    }

    return false;
}

static void Free(PoketchPartyStatus *appData) {
    PartyStatusGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

static void Task_Main(SysTask *task, void *appData) {
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchPartyStatus *data = appData;

    if (data->state < NELEMS(stateFuncs)) {
        if (stateFuncs[data->state](data)) {
            PoketchSystem *ps = data->poketchSys;
            Free(data);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(ps);
        }
    }
}

static void Exit(void *appData) {
    ((PoketchPartyStatus *) appData)->shouldExit = true;
}

static void ChangeState(PoketchPartyStatus *appData, uint32_t state) {
    if (appData->shouldExit == false) {
        appData->state = state;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

static bool State_LoadApp(PoketchPartyStatus *appData) {
    switch (appData->subState) {
        case 0:
            PartyStatusGraphics_StartTask(appData->graphics, PARTY_STATUS_GRAPHICS_INIT);
            appData->subState++;
            break;
        case 1:
            if (PartyStatusGraphics_TaskIsNotActive(appData->graphics, PARTY_STATUS_GRAPHICS_INIT)) {
                PoketchSystem_NotifyAppLoaded(appData->poketchSys);
                ChangeState(appData, STATE_UPDATE_LOOP);
            }
            break;
    }

    return false;
}

static bool State_UpdateApp(PoketchPartyStatus *appData) {
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return false;
    }

    if (PartyStatusGraphics_TaskIsNotActive(appData->graphics, 2)) {
        appData->partyData.screenTouched = PoketchSystem_GetDisplayHeldCoords(&appData->partyData.touchX, &appData->partyData.touchY);

        if (appData->partyData.screenTouched) {
            appData->partyData.screenTapped = TouchScreen_Tapped();

            if (appData->partyData.screenTapped) {
                uint32_t slot = PoketchPartyStatusGraphics_CheckTouchingMon(appData->partyData.touchX, appData->partyData.touchY,
                                                                            appData->partyData.partyCount);

                if (slot >= appData->partyData.partyCount) {
                    // Tapped the screen but not any mon icons
                    GetPartyMonInfo(&appData->partyData, SaveData_GetParty());
                    PartyStatusGraphics_StartTask(appData->graphics, PARTY_STATUS_GRAPHICS_REFRESH);
                }
            }

            return false;
        }
    }

    appData->partyData.touchX = 0;
    appData->partyData.touchY = 0;
    appData->partyData.screenTapped = false;

    return false;
}

static bool State_UnloadApp(PoketchPartyStatus *appData) {
    switch (appData->subState) {
        case 0:
            PartyStatusGraphics_StartTask(appData->graphics, PARTY_STATUS_GRAPHICS_FREE);
            appData->subState++;
            break;
        case 1:
            if (PartyStatusGraphics_NoActiveTasks(appData->graphics)) {
                return true;
            }
            break;
    }

    return false;
}

static void GetPartyMonInfo(PartyStatus *data, Party *party) {
    Pokemon *mon;
    bool decrypted;

    data->partyCount = Party_GetCurrentCount(party);

    for (int i = 0; i < data->partyCount; i++) {
        mon = Party_GetPokemonBySlotIndex(party, i);
        decrypted = Pokemon_EnterDecryptionContext(mon);

        data->mons[i].iconSpriteIndex = BoxPokemon_IconSpriteIndex((const BoxPokemon *) mon);
        data->mons[i].species = Pokemon_GetValue(mon, MON_DATA_SPECIES, nullptr);
        data->mons[i].currentHp = Pokemon_GetValue(mon, MON_DATA_HP, nullptr);
        data->mons[i].maxHp = Pokemon_GetValue(mon, MON_DATA_MAX_HP, nullptr);
        data->mons[i].hasItem = Pokemon_GetValue(mon, MON_DATA_HAS_ITEM, nullptr);
        data->mons[i].hasStatus = Pokemon_GetValue(mon, MON_DATA_STATUS, nullptr) != 0;
        data->mons[i].isEgg = Pokemon_GetValue(mon, MON_DATA_IS_EGG, nullptr);
        data->mons[i].form = Pokemon_GetValue(mon, MON_DATA_FORM, nullptr);

        Pokemon_ExitDecryptionContext(mon, decrypted);
    }
}
