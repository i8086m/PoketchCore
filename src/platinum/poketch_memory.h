#pragma once

void PoketchMemory_ResetActiveAppID();

void PoketchMemory_Write32(uint32_t appID, const void *src, uint32_t size);

bool PoketchMemory_Read32(uint32_t appID, void *dst, uint32_t size);
