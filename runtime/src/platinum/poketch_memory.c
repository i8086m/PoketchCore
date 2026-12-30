#include "poketch_memory.h"

#include <nitro.h>
#include <string.h>

#include "enums/poketch_apps.h"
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
        GF_ASSERT(FALSE);
    }
}

BOOL PoketchMemory_Read32(uint32_t appID, void *dst, uint32_t size) {
    if (size < BUFFER_SIZE) {
        if (appID == activeAppID) {
            MI_CpuCopy32(poketchMemoryBuffer, dst, size);
            return TRUE;
        }
    } else {
        GF_ASSERT(FALSE);
    }

    return FALSE;
}

void PoketchMemory_WriteFast(uint32_t appID, const void *src, uint32_t size) {
    if (size < BUFFER_SIZE) {
        MI_CpuCopy32(src, poketchMemoryBuffer, size);
        activeAppID = appID;
    } else {
        GF_ASSERT(FALSE);
    }
}

BOOL PoketchMemory_ReadFast(uint32_t appID, void *dst, uint32_t size) {
    if (size < BUFFER_SIZE) {
        if (appID == activeAppID) {
            MI_CpuCopy32(poketchMemoryBuffer, dst, size);
            return TRUE;
        }
    } else {
        GF_ASSERT(FALSE);
    }

    return FALSE;
}
