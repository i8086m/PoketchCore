#pragma once

#include "platinum/enums/poketch_apps.h"

#include "platinum/pokemon.h"

#define POKETCH_MAPMARKER_COUNT    6
#define POKETCH_POKEMONHISTORY_MAX 12
#define POKETCH_REGISTRY_SIZE      32
#define POKETCH_DOTART_SIZE_BYTES  120

/** Poketch Screen colors, used in Poketch_SetScreenColor */
enum PoketchScreenColor {
    POKETCH_SCREEN_COLOR_GREEN = 0,
    POKETCH_SCREEN_COLOR_YELLOW,
    POKETCH_SCREEN_COLOR_ORANGE,
    POKETCH_SCREEN_COLOR_RED,
    POKETCH_SCREEN_COLOR_PURPLE,
    POKETCH_SCREEN_COLOR_BLUE,
    POKETCH_SCREEN_COLOR_TEAL,
    POKETCH_SCREEN_COLOR_WHITE,

    POKETCH_SCREEN_COLOR_MAX,
};

/**
 * @brief All of the Poketch's internally tracked data including settings, registered apps, and the data for some apps (eg. pedometer, alarm clock).
 */
typedef struct Poketch {
    uint8_t poketchEnabled: 1;
    uint8_t pedometerEnabled: 1; //!< Whether or not the pedometer is registered and will take step count updates.
    uint8_t dotArtModifiedByPlayer: 1;
    //!< Whether or not the dot art data has ever been modified by the user. This flag can never be set to false.
    uint8_t screenColor: 3; //!< Screen palette color (see PoketchScreenColor enum above)
    // uint8_t padding : 2;

    int8_t appCount; //!< Number of currently registered apps
    int8_t appIndex; //!< Currently selected app
    uint8_t appRegistry[POKETCH_REGISTRY_SIZE];
    //!< Registration status of all apps. Indices 0-24 correspond to the App IDs in poketch.h. Indices 25-31 are unused.

    uint32_t stepCount;

    uint16_t alarmSet: 1;
    uint16_t alarmHour: 5;
    uint16_t alarmMinute: 6;
    // uint16_t padding : 4;

    uint8_t dotArtData[POKETCH_DOTART_SIZE_BYTES]; //!< All pixel information for the Dot Art app

    uint32_t calendarMarkBitmap; //!< Bitmap for every day in the calendar month and whether it's been marked
    uint8_t calendarMonth;

    /**
     * @brief XY coordinates of a single Map Marker in the Marking Map app
     */
    struct {
        uint8_t x;
        uint8_t y;
    } markMapPositions[POKETCH_MAPMARKER_COUNT];

    /**
     * @brief Relevant data for Pokemon History app
     */
    struct {
        uint16_t species;
        uint16_t icon;
        uint32_t form;
    } pokemonHistoryQueue[POKETCH_POKEMONHISTORY_MAX]; //!< The pokemon to display in the Pokemon History app
} Poketch;

int Poketch_SaveSize();

void Poketch_Init(Poketch *poketch);

void Poketch_Enable(Poketch *poketch);

bool Poketch_IsEnabled(Poketch *poketch);

bool Poketch_IsAppRegistered(Poketch *poketch, enum PoketchAppID appID);

bool Poketch_RegisterApp(Poketch *poketch, enum PoketchAppID appID);

enum PoketchAppID Poketch_CurrentAppID(const Poketch *poketch);

/**
 * Sets the current Poketch app to the next registered app, skipping unregistered App IDs and wrapping around if necessary.
 */
int Poketch_IncrementAppID(Poketch *poketch);

/**
 * Sets the current Poketch app to the previous registered app, skipping unregistered App IDs and wrapping around if necessary.
 */
int Poketch_DecrementAppID(Poketch *poketch);

uint32_t Poketch_CurrentScreenColor(const Poketch *poketch);

/**
 * Sets the Poketch's color setting with values from the PoketchScreenColor enum above.
 * This function asserts that the given value is less than POKETCH_SCREEN_COLOR_MAX.
 */
void Poketch_SetScreenColor(Poketch *poketch, uint32_t screenColor);

uint32_t Poketch_StepCount(const Poketch *poketch);

/**
 * Overwrites the current step count. This function will not do anything unless the Pedometer app is registered.
 */
void Poketch_SetStepCount(Poketch *poketch, uint32_t value);

bool Poketch_IsAlarmSet(const Poketch *poketch);

void Poketch_AlarmTime(const Poketch *poketch, uint32_t *hour, uint32_t *minute);

void Poketch_SetAlarm(Poketch *poketch, bool enabled, uint32_t hour, uint32_t minute);

/**
 * Marks the given date on the Calendar app as highlighted.
 * Passing this function a new month will change the month on the calendar and clear all days except the given one.
 */
void Poketch_SetCalendarMark(Poketch *poketch, uint32_t month, uint32_t day);

/**
 * Clears the mark on the given date on the Calendar app.
 * Passing this function a new month will change the month on the calendar and clear every day.
 */
void Poketch_ClearCalendarMark(Poketch *poketch, uint32_t month, uint32_t day);

bool Poketch_CalendarMarked(const Poketch *poketch, uint32_t month, uint32_t day);

/**
 * Sets the location of a map marker. Asserts that index is less than POKETCH_MAPMARKER_COUNT.
 */
void Poketch_SetMapMarker(Poketch *poketch, int index, uint8_t x, uint8_t y);

/**
 * Gets the location of a map marker. Asserts that index is less than POKETCH_MAPMARKER_COUNT.
 */
void Poketch_MapMarkerPos(const Poketch *poketch, int index, uint8_t *x, uint8_t *y);

/**
 * Checks whether or not the Dot Art data has been modified at any point.
 * This will return false until Poketch_ModifyDotArtData is called, at which point it will always return true.
 */
bool Poketch_DotArtModified(const Poketch *poketch);

void Poketch_CopyDotArtData(const Poketch *poketch, uint8_t *dst);

void Poketch_ModifyDotArtData(Poketch *poketch, const uint8_t *src);

/**
 * Adds a new Pokemon to the end of the Pokemon History list.
 */
void Poketch_PokemonHistoryEnqueue(Poketch *poketch, const BoxPokemon *boxPokemon);

int Poketch_PokemonHistorySize(const Poketch *poketch);

/**
 * Gets the species and icon info of a given index in the Pokemon History.
 * This function asserts that index is less than POKETCH_POKEMONHISTORY_MAX.
 */
void Poketch_PokemonHistorySpeciesAndIcon(const Poketch *poketch, int index, int *species, int *icon);

/**
 * Gets the form info of a given index in the pokemon history.
 * This function asserts that index is less than POKETCH_POKEMONHISTORY_MAX.
 */
uint32_t Poketch_PokemonHistoryForm(const Poketch *poketch, int index);

Poketch *SaveData_GetPoketch();
