#pragma once


typedef struct MapHeader {
    u16 mapMatrixID;
} MapHeader;

enum MapHeaderID MapHeader_IDBoundsCheck(enum MapHeaderID mapHeaderID);

BOOL MapHeader_IsPokemonCenter2(enum MapHeaderID mapHeaderID);
