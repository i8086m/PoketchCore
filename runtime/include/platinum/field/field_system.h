#ifndef POKEPLATINUM_FIELD_SYSTEM_STRUCT_H
#define POKEPLATINUM_FIELD_SYSTEM_STRUCT_H

#include "struct_decls/struct_0205C22C_decl.h"
#include "struct_defs/map_load_mode.h"
#include "field/field_system_sub2_decl.h"
#include "overlay005/area_light.h"
#include "overlay005/dynamic_terrain_height.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/fog_manager.h"
#include "overlay005/land_data_manager_decl.h"
#include "battle_regulation.h"
#include "map_header_data.h"
#include "map_matrix.h"
#include "location.h"
#include "pokedex_memory.h"
#include "pokeradar.h"
#include "terrain_attributes.h"
#include "terrain_collision_manager.h"


typedef struct FieldWildBattleMetadata {
    u16 encounterAttempts;
    u16 wildMonDefeated;
} FieldWildBattleMetadata;

typedef struct FieldProcessManager {
    ApplicationManager *parent;
    ApplicationManager *child;
    BOOL pause;
    BOOL kill;
} FieldProcessManager;

#define MAP_OBJECT_PRELOAD_SENTINEL 0xFFFF
#define MAX_MAP_OBJECTS_TO_PRELOAD  24

typedef struct MapObjectsToPreload {
    u16 count;
    int ids[MAX_MAP_OBJECTS_TO_PRELOAD];
} MapObjectsToPreload;

typedef struct FieldSystem_t {
    FieldProcessManager *processManager;
    FieldSystem_sub2 *unk_04;
    BgConfig *bgConfig;
    SaveData *saveData;
    FieldTask *task;
    MapHeaderData *mapHeaderData;
    int bottomScreen;
    Location *location;
    int unk_20;
    LandDataManager *landDataMan;
    MapMatrix *mapMatrix;
    AreaDataManager *areaDataManager;
    MapObjectsToPreload *mapObjectsToPreload;
    FieldEffectManager *fieldEffMan;
    ModelAttributes *areaModelAttrs;
    FogManager *fogMan;
    AreaLightManager *areaLightMan;
    MapPropAnimationManager *mapPropAnimMan;
    MapPropOneShotAnimationManager *mapPropOneShotAnimMan;
    TerrainAttributes *terrainAttributes;
    const TerrainCollisionManager *terrainCollisionMan;
    BOOL skipMapAttributes;
    BOOL runningFieldMap;
    int mapLoadType;
    const MapLoadMode *mapLoadMode;
    FieldWildBattleMetadata wildBattleMetadata;
    UnkStruct_0205C22C *unk_80;
    int menuCursorPos;
    RadarChain *chain;
    JournalEntry *journalEntry;
    DynamicTerrainHeightManager *dynamicTerrainHeightMan;
    MapPropManager *mapPropManager;
    const BattleRegulation *battleRegulation;
    PokedexMemory *pokedexMemory;
    BOOL temporaryMapChange;
    u8 *battleSubscreenCursorOn;
    u32 unk_C0;
} FieldSystem;

#endif // POKEPLATINUM_FIELD_SYSTEM_H
