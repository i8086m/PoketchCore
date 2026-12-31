#include "platinum/poketch_memory.h"

#include "nitro/nitro.h"
#include <string.h>

#include "platinum/enums/poketch_apps.h"
#include "nitro/memory.h"

#define BUFFER_SIZE 12288

static int activeAppID = POKETCH_APPID_NONE;
static uint8_t poketchMemoryBuffer[BUFFER_SIZE];

void PoketchMemory_ResetActiveAppID() {
    activeAppID = POKETCH_APPID_NONE;
}

void PoketchMemory_Write32(uint32_t appID, const void *src, uint32_t size) {
    if (size < BUFFER_SIZE) {
        MI_CpuCopy32(src, poketchMemoryBuffer, size);
        activeAppID = appID;
    } else {
        GF_ASSERT(false);
    }
}

bool PoketchMemory_Read32(uint32_t appID, void *dst, uint32_t size) {
    if (size < BUFFER_SIZE) {
        if (appID == activeAppID) {
            MI_CpuCopy32(poketchMemoryBuffer, dst, size);
            return true;
        }
    } else {
        GF_ASSERT(false);
    }

    return false;
}

void PoketchMemory_WriteFast(uint32_t appID, const void *src, uint32_t size) {
    if (size < BUFFER_SIZE) {
        MI_CpuCopy32(src, poketchMemoryBuffer, size);
        activeAppID = appID;
    } else {
        GF_ASSERT(false);
    }
}

bool PoketchMemory_ReadFast(uint32_t appID, void *dst, uint32_t size) {
    if (size < BUFFER_SIZE) {
        if (appID == activeAppID) {
            MI_CpuCopy32(poketchMemoryBuffer, dst, size);
            return true;
        }
    } else {
        GF_ASSERT(false);
    }

    return false;
}
