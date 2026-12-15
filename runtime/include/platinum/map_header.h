#ifndef POKEPLATINUM_MAP_HEADER_H
#define POKEPLATINUM_MAP_HEADER_H


typedef struct MapHeader {
    u8 areaDataArchiveID;
    u8 preloadedMapObjectsArchiveID;
    u16 mapMatrixID;
    u16 scriptsArchiveID;
    u16 initScriptsArchiveID;
    u16 msgArchiveID;
    u16 dayMusicID;
    u16 nightMusicID;
    u16 wildEncountersArchiveID;
    u16 eventsArchiveID;
    u16 mapLabelTextID : 8;
    u16 mapLabelWindowID : 8;
    u8 weather;
    u8 cameraType;
    u16 mapType : 7;
    u16 battleBG : 5;
    u16 isBikeAllowed : 1;
    u16 isRunningAllowed : 1;
    u16 isEscapeRopeAllowed : 1;
    u16 isFlyAllowed : 1;
} MapHeader;

enum MapHeaderID MapHeader_IDBoundsCheck(enum MapHeaderID mapHeaderID);

BOOL MapHeader_IsPokemonCenter(enum MapHeaderID mapHeaderID);
BOOL MapHeader_IsPokemonCenter2(enum MapHeaderID mapHeaderID);

#endif // POKEPLATINUM_MAP_HEADER_H
