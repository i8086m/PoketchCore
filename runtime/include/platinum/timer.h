#pragma once


void Timer_SetClockSource(u64 (*clock_source)());

void Timer_SetSystemTicksPerSecond(u64 ticks);

void Timer_Init();

u64 Timer_GetCurrentTimestamp();

u64 Timer_TicksToSeconds(u64 ticks);

u64 Timer_TicksToMilliSeconds(u64 ticks);
