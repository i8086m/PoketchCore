#pragma once

void PoketchMemory_ResetActiveAppID();

void PoketchMemory_Write32(u32 appID, const void *src, u32 size);

BOOL PoketchMemory_Read32(u32 appID, void *dst, u32 size);

void PoketchMemory_WriteFast(u32 appID, const void *src, u32 size);

BOOL PoketchMemory_ReadFast(u32 appID, void *dst, u32 size);
