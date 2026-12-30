#pragma once

#include <stdint.h>
#include <assert.h>

#define RUNTIME_ASSERT(x) assert((x))
#define RUNTIME_ASSERTMSG(x, y) assert((x))
#define RUNTIME_NULL_ASSERT(x) assert(NULL != (x))
#define RUNTIME_MINMAX_ASSERT(x, min, max) assert(((x) >= (min)) && ((x) <= (max)))

#define GX_SCRFMT_TEXT_HF_MASK (0x0400)
#define DC_FlushRange(addr, len) ((void)0)

#define NNS_G2D_RENDERERFLIP_NONE 0x00
#define NNS_G2D_RENDERERFLIP_H 0x01
#define NNS_G2D_RENDERERFLIP_V 0x02

#define GF_ASSERT RUNTIME_ASSERT

#define NELEMS(a) (sizeof(a) / sizeof(*(a)))
