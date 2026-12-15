#pragma once

#include <nitro.h>

typedef u32 NNSGfdTexKey;


#define NNS_GFD_ALLOC_ERROR_TEXKEY   (u32)0x0
#define NNS_GFD_ALLOC_ERROR_PLTTKEY    (u32)0x0

typedef NNSGfdTexKey (*NNSGfdFuncAllocTexVram)(u32 szByte, BOOL is4x4comp, u32 opt);
