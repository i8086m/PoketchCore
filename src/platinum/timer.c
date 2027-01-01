#include "platinum/timer.h"

static uint64_t ticks_per_second;

static uint64_t (*read_clock)();

static uint64_t timer_base;

void Timer_SetClockSource(uint64_t (*clock_source)()) {
    read_clock = clock_source;
}

void Timer_SetSystemTicksPerSecond(uint64_t ticks) {
    ticks_per_second = ticks;
}

void Timer_Init() {
    timer_base = read_clock ? read_clock() : 0;
}

uint64_t Timer_GetCurrentTimestamp() {
    return read_clock ? read_clock() - timer_base : 0;
}

uint64_t Timer_TicksToMilliSeconds(uint64_t ticks) {
    if (!ticks_per_second) return 0;
    return ticks / ticks_per_second * 1000 + ticks % ticks_per_second * 1000 / ticks_per_second;
}

uint64_t Timer_TicksToSeconds(uint64_t ticks) {
    if (!ticks_per_second) return 0;
    return ticks / ticks_per_second;
}
