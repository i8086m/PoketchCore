#pragma once

#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;

typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;

typedef float f32;

typedef int BOOL;

#define TRUE     1
#define FALSE    0
//#define NULL 0

#define FX32_HALF ((fx32)0x800L)
#define FX32_ONE ((fx32)0x1000L)

#define GX_SCRFMT_TEXT_HF_MASK (0x0400)

typedef u32 FSOverlayID;

#define FS_EXTERN_OVERLAY(name)
#define FS_OVERLAY_ID(name) 0

#define NNS_G2D_RENDERERFLIP_NONE 0x00
#define NNS_G2D_RENDERERFLIP_H 0x01
#define NNS_G2D_RENDERERFLIP_V 0x02

#define DC_FlushRange(addr, len) ((void)0)
