#include <string.h>
#include "platinum/poketch_memory.h"

#include "platinum/enums/poketch_apps.h"

#define BUFFER_SIZE 12288

static uint32_t activeAppID = POKETCH_APPID_NONE;
static uint8_t poketchMemoryBuffer[BUFFER_SIZE];

void PoketchMemory_ResetActiveAppID() {
    activeAppID = POKETCH_APPID_NONE;
}

void PoketchMemory_Write32(uint32_t appID, const void *src, uint32_t size) {
    if (size < BUFFER_SIZE) {
        memcpy(poketchMemoryBuffer, src, size & ~3u);
        activeAppID = appID;
    } else {
        GF_ASSERT(false);
    }
}

bool PoketchMemory_Read32(uint32_t appID, void *dst, uint32_t size) {
    if (size < BUFFER_SIZE) {
        if (appID == activeAppID) {
            memcpy(dst, poketchMemoryBuffer, size & ~3u);
            return true;
        }
    } else {
        GF_ASSERT(false);
    }

    return false;
}
