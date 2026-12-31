#include "platinum/poketch.h"

#include "nitro/nitro.h"
#include <string.h>


#include "platinum/pokemon.h"
#include "platinum/pokemon_icon.h"
#include "nitro/memory.h"

int Poketch_SaveSize() {
    return sizeof(Poketch);
}

static const struct {
    uint8_t x;
    uint8_t y;
} sDefaultMapMarkers[POKETCH_MAPMARKER_COUNT] = {{.x = 104, .y = 152}, {.x = 120, .y = 152}, {.x = 136, .y = 152}, {.x = 152, .y = 152}, {.x = 168, .y = 152}, {.x = 184, .y = 152}};

void Poketch_Init(Poketch *poketch) {
    int i;

    for (i = 0; i < POKETCH_REGISTRY_SIZE; i++) {
        poketch->appRegistry[i] = false; // Init app registy
    }

    poketch->appCount = 0;
    poketch->appIndex = 0;
    poketch->poketchEnabled = true;
    poketch->screenColor = 0;
    poketch->pedometerEnabled = 0;
    poketch->stepCount = 0;
    poketch->alarmSet = 0;
    poketch->alarmHour = 0;
    poketch->alarmMinute = 0;
    poketch->calendarMonth = 1;
    poketch->calendarMarkBitmap = 0;

    for (i = 0; i < POKETCH_MAPMARKER_COUNT; i++) {
        poketch->markMapPositions[i].x = sDefaultMapMarkers[i].x;
        poketch->markMapPositions[i].y = sDefaultMapMarkers[i].y;
    }

    for (i = 0; i < POKETCH_POKEMONHISTORY_MAX; i++) {
        poketch->pokemonHistoryQueue[i].species = 0;
        poketch->pokemonHistoryQueue[i].icon = 0;
        poketch->pokemonHistoryQueue[i].form = 0;
    }

    poketch->dotArtModifiedByPlayer = 0;
    Poketch_RegisterApp(poketch, POKETCH_APPID_DIGITALWATCH);
    Poketch_RegisterApp(poketch, POKETCH_APPID_CALCULATOR);
    Poketch_RegisterApp(poketch, POKETCH_APPID_MEMOPAD);
    Poketch_RegisterApp(poketch, POKETCH_APPID_PEDOMETER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_PARTYSTATUS);
    Poketch_RegisterApp(poketch, POKETCH_APPID_FRIENDSHIPCHECKER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_DOWSINGMACHINE);
    Poketch_RegisterApp(poketch, POKETCH_APPID_BERRYSEARCHER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_DAYCARECHECKER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_POKEMONHISTORY);
    Poketch_RegisterApp(poketch, POKETCH_APPID_COUNTER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_ANALOGWATCH);
    Poketch_RegisterApp(poketch, POKETCH_APPID_MARKINGMAP);
    Poketch_RegisterApp(poketch, POKETCH_APPID_LINKSEARCHER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_COINTOSS);
    Poketch_RegisterApp(poketch, POKETCH_APPID_MOVETESTER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_CALENDAR);
    Poketch_RegisterApp(poketch, POKETCH_APPID_DOTART);
    Poketch_RegisterApp(poketch, POKETCH_APPID_ROULETTE);
    Poketch_RegisterApp(poketch, POKETCH_APPID_TRAINERCOUNTER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_KITCHENTIMER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_COLORCHANGER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_MATCHUPCHECKER);
    Poketch_RegisterApp(poketch, POKETCH_APPID_STOPWATCH);
    Poketch_RegisterApp(poketch, POKETCH_APPID_ALARMCLOCK);
}

void Poketch_Enable(Poketch *poketch) {
    poketch->poketchEnabled = 1;
}

bool Poketch_IsEnabled(Poketch *poketch) {
    return poketch->poketchEnabled;
}

bool Poketch_IsAppRegistered(Poketch *poketch, enum PoketchAppID appID) {
    return poketch->appRegistry[appID];
}

bool Poketch_RegisterApp(Poketch *poketch, enum PoketchAppID appID) {
    bool appRegistered = false;

    GF_ASSERT(appID >= 0 && appID < POKETCH_APPID_MAX);

    if (poketch->appCount < POKETCH_APPID_MAX && poketch->appRegistry[appID] == 0) {
        poketch->appRegistry[appID] = 1;
        poketch->appCount++;

        if (appID == POKETCH_APPID_PEDOMETER) {
            poketch->pedometerEnabled = 1;
        }

        appRegistered = true;
    }

    return appRegistered;
}

enum PoketchAppID Poketch_CurrentAppID(const Poketch *poketch) {
    return poketch->appIndex;
}

int Poketch_IncrementAppID(Poketch *poketch) {
    int nextIndex = poketch->appIndex;

    while (true) {
        if (++nextIndex >= POKETCH_APPID_MAX) {
            nextIndex = 0;
        }

        if (nextIndex == poketch->appIndex) {
            break;
        }

        if (poketch->appRegistry[nextIndex]) {
            break;
        }
    }

    poketch->appIndex = nextIndex;

    return poketch->appIndex;
}

int Poketch_DecrementAppID(Poketch *poketch) {
    int prevIndex = poketch->appIndex;

    while (true) {
        if (--prevIndex < 0) {
            prevIndex = POKETCH_APPID_MAX - 1;
        }

        if (prevIndex == poketch->appIndex) {
            break;
        }

        if (poketch->appRegistry[prevIndex]) {
            break;
        }
    }

    poketch->appIndex = prevIndex;

    return poketch->appIndex;
}

uint32_t Poketch_CurrentScreenColor(const Poketch *poketch) {
    GF_ASSERT(poketch);
    return poketch->screenColor;
}

void Poketch_SetScreenColor(Poketch *poketch, uint32_t screenColor) {
    GF_ASSERT(poketch);
    GF_ASSERT(screenColor < POKETCH_SCREEN_COLOR_MAX);

    poketch->screenColor = screenColor;
}

uint32_t Poketch_StepCount(const Poketch *poketch) {
    return poketch->stepCount;
}

void Poketch_SetStepCount(Poketch *poketch, uint32_t value) {
    if (poketch->pedometerEnabled) {
        poketch->stepCount = value;
    }
}

bool Poketch_IsAlarmSet(const Poketch *poketch) {
    return poketch->alarmSet;
}

void Poketch_AlarmTime(const Poketch *poketch, uint32_t *hour, uint32_t *minute) {
    *hour = poketch->alarmHour;
    *minute = poketch->alarmMinute;
}

void Poketch_SetAlarm(Poketch *poketch, bool enabled, uint32_t hour, uint32_t minute) {
    poketch->alarmSet = enabled;
    poketch->alarmHour = hour;
    poketch->alarmMinute = minute;
}

void Poketch_SetCalendarMark(Poketch *poketch, uint32_t month, uint32_t day) {
    if (poketch->calendarMonth == month) {
        poketch->calendarMarkBitmap |= (1 << (day - 1));
    } else {
        poketch->calendarMonth = month;
        poketch->calendarMarkBitmap = (1 << (day - 1));
    }
}

void Poketch_ClearCalendarMark(Poketch *poketch, uint32_t month, uint32_t day) {
    if (poketch->calendarMonth == month) {
        poketch->calendarMarkBitmap &= ~(1 << (day - 1));
    } else {
        poketch->calendarMonth = month;
        poketch->calendarMarkBitmap = 0;
    }
}

bool Poketch_CalendarMarked(const Poketch *poketch, uint32_t month, uint32_t day) {
    if (poketch->calendarMonth == month) {
        return (poketch->calendarMarkBitmap >> (day - 1)) & 1;
    }

    return false;
}

void Poketch_SetMapMarker(Poketch *poketch, int index, uint8_t x, uint8_t y) {
    GF_ASSERT(index < POKETCH_MAPMARKER_COUNT);

    poketch->markMapPositions[index].x = x;
    poketch->markMapPositions[index].y = y;
}

void Poketch_MapMarkerPos(const Poketch *poketch, int index, uint8_t *x, uint8_t *y) {
    GF_ASSERT(index < POKETCH_MAPMARKER_COUNT);

    *x = poketch->markMapPositions[index].x;
    *y = poketch->markMapPositions[index].y;
}

bool Poketch_DotArtModified(const Poketch *poketch) {
    return poketch->dotArtModifiedByPlayer;
}

void Poketch_CopyDotArtData(const Poketch *poketch, uint8_t *dst) {
    if (poketch->dotArtModifiedByPlayer) {
        MI_CpuCopy8(poketch->dotArtData, dst, POKETCH_DOTART_SIZE_BYTES);
    }
}

void Poketch_ModifyDotArtData(Poketch *poketch, const uint8_t *src) {
    MI_CpuCopy8(src, poketch->dotArtData, POKETCH_DOTART_SIZE_BYTES);
    poketch->dotArtModifiedByPlayer = true;
}

void Poketch_PokemonHistoryEnqueue(Poketch *poketch, const BoxPokemon *boxPokemon) {
    int index = Poketch_PokemonHistorySize(poketch);

    // Shift all entries one index up
    if (index >= POKETCH_POKEMONHISTORY_MAX) {
        for (int i = 0; i < (POKETCH_POKEMONHISTORY_MAX - 1); i++) {
            poketch->pokemonHistoryQueue[i] = poketch->pokemonHistoryQueue[i + 1];
        }

        index = POKETCH_POKEMONHISTORY_MAX - 1;
    }

    // Add new entry to end of the list
    poketch->pokemonHistoryQueue[index].species = BoxPokemon_GetValue((BoxPokemon *) boxPokemon, MON_DATA_SPECIES, nullptr);
    poketch->pokemonHistoryQueue[index].icon = BoxPokemon_IconFormOffset(boxPokemon);
    poketch->pokemonHistoryQueue[index].form = BoxPokemon_GetValue((BoxPokemon *) boxPokemon, MON_DATA_FORM, nullptr);
}

int Poketch_PokemonHistorySize(const Poketch *poketch) {
    int size;

    for (size = 0; size < POKETCH_POKEMONHISTORY_MAX; size++) {
        if (poketch->pokemonHistoryQueue[size].species == 0) {
            return size;
        }
    }

    return size;
}

void Poketch_PokemonHistorySpeciesAndIcon(const Poketch *poketch, int index, int *species, int *icon) {
    GF_ASSERT(index < POKETCH_POKEMONHISTORY_MAX);
    GF_ASSERT(poketch->pokemonHistoryQueue[index].species);

    *species = poketch->pokemonHistoryQueue[index].species;
    *icon = poketch->pokemonHistoryQueue[index].icon;
}

uint32_t Poketch_PokemonHistoryForm(const Poketch *poketch, int index) {
    GF_ASSERT(index < POKETCH_POKEMONHISTORY_MAX);
    GF_ASSERT(poketch->pokemonHistoryQueue[index].species);

    return poketch->pokemonHistoryQueue[index].form;
}

static Poketch sPoketch = {0};

Poketch *SaveData_GetPoketch() {
    static bool poketchInitialized = false;

    if (!poketchInitialized) {
        Poketch_Init(&sPoketch);
    }

    return &sPoketch;
}
