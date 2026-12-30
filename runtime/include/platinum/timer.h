#pragma once


void Timer_SetClockSource(uint64_t (*clock_source)());

void Timer_SetSystemTicksPerSecond(uint64_t ticks);

void Timer_Init();

uint64_t Timer_GetCurrentTimestamp();

uint64_t Timer_TicksToSeconds(uint64_t ticks);

uint64_t Timer_TicksToMilliSeconds(uint64_t ticks);
