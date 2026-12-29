#include "timer.h"

static u64 ticks_per_second;
static u64 (*read_clock)();
static u64 timer_base;

void Timer_SetClockSource(u64 (*clock_source)()) {
    read_clock = clock_source;
}

void Timer_SetSystemTicksPerSecond(u64 ticks) {
    ticks_per_second = ticks;
}

void Timer_Init() {
    timer_base = read_clock ? read_clock() : 0;
}

u64 Timer_GetCurrentTimestamp() {
    return read_clock ? read_clock() - timer_base : 0;
}

u64 Timer_TicksToMilliSeconds(u64 ticks) {
    if (!ticks_per_second) return 0;
    return ticks / ticks_per_second * 1000 + ticks % ticks_per_second * 1000 / ticks_per_second;
}

u64 Timer_TicksToSeconds(u64 ticks) {
    if (!ticks_per_second) return 0;
    return ticks / ticks_per_second;
}
