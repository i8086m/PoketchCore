#pragma once

typedef struct MapLoadMode {
    u32 fieldBottomScreen: 4;
    u32 skipMapAttributes: 4;
    u32 useSimpleTerrainCollisions: 4;
    u32 unk_00_12: 4;
    u32 useSeparateTerrainAttributes: 4;
    u32 loadExtOverlay: 4;
    u32 separateTerrainAttributesBlockCount: 8;
    u32 unk_04;
} MapLoadMode;
