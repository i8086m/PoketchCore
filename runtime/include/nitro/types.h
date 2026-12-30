#pragma once

#include <stdint.h>
#include <assert.h>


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

typedef int32_t BOOL;

#define TRUE     1
#define FALSE    0

#define RUNTIME_ASSERT(x) assert((x))
#define RUNTIME_ASSERTMSG(x, y) assert((x))
#define RUNTIME_NULL_ASSERT(x) assert(NULL != (x))
#define RUNTIME_MINMAX_ASSERT(x, min, max) assert(((x) >= (min)) && ((x) <= (max)))

#define FX32_HALF ((fx32)0x800L)
#define FX32_ONE ((fx32)0x1000L)
#define GX_SCRFMT_TEXT_HF_MASK (0x0400)
#define DC_FlushRange(addr, len) ((void)0)

#define NNS_G2D_RENDERERFLIP_NONE 0x00
#define NNS_G2D_RENDERERFLIP_H 0x01
#define NNS_G2D_RENDERERFLIP_V 0x02

#define GF_ASSERT RUNTIME_ASSERT

#define NELEMS(a) (sizeof(a) / sizeof(*(a)))

typedef u32 FSOverlayID;

#define FS_EXTERN_OVERLAY(name)
#define FS_OVERLAY_ID(name) name

#define poketch_digital_watch 0
#define poketch_stopwatch 1
#define poketch_calculator 2
#define poketch_memo_pad 3
#define poketch_analog_watch 4
#define poketch_dot_artist 5
#define poketch_party_status 6
#define poketch_friendship_checker 7
#define poketch_dowsing_machine 8
#define poketch_counter 9
#define poketch_pedometer 10
#define poketch_daycare_checker 11
#define poketch_roulette 12
#define poketch_coin_toss 13
#define poketch_move_tester 14
#define poketch_matchup_checker 15
#define poketch_alarm_clock 16
#define poketch_kitchen_timer 17
#define poketch_marking_map 18
#define poketch_berry_searcher 19
#define poketch_color_changer 20
#define poketch_calendar 21
#define poketch_link_searcher 22
#define poketch_trainer_counter 23
#define poketch_pokemon_history 24
