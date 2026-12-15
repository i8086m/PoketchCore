#pragma once

#include <nitro/types.h>


void MI_UncompressLZ8(const void *srcp, void *destp);


u32 MI_GetUncompressedSize(const void *srcp);
