#pragma once

void Timer_Start();

u64 Timer_GetCurrentTimestamp();

u64 Timer_TicksToSeconds(u64 ticks);

u64 Timer_TicksToMilliSeconds(u64 ticks);
