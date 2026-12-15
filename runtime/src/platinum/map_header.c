#include "map_header.h"

#include "constants/fieldmap.h"
#include "constants/versions.h"



BOOL MapHeader_IsPokemonCenter(enum MapHeaderID mapHeaderID)
{
    return TRUE;
}


BOOL MapHeader_IsPokemonCenter2(enum MapHeaderID mapHeaderID)
{
    if (MapHeader_IsPokemonCenter(mapHeaderID)) {
        return TRUE;
    }

    return FALSE;
}
