#include "timer.h"

#include <nitro.h>
#include <string.h>

#include "nitro/os/common/tick.h"

static void UpdateTimer();

static u64 CalculateCurrentTimestamp();

static vu64 sTimerValue = 0;
static BOOL sShouldResetTimer = FALSE;

void Timer_Start() {
    sTimerValue = 0;
    sShouldResetTimer = FALSE;
    //OS_SetIrqFunction(OS_IE_TIMER3, UpdateTimer);
    //OS_EnableIrqMask(OS_IE_TIMER3);
}

static void UpdateTimer() {
    sTimerValue++;

    if (sShouldResetTimer) {
        // Reset timer here
        sShouldResetTimer = FALSE;
    }

    //OS_SetIrqCheckFlag(OS_IE_TIMER3);
    //OS_SetIrqFunction(OS_IE_TIMER3, UpdateTimer);
}

static u64 CalculateCurrentTimestamp() {
    vu16 timerLow;
    vu64 timerHigh;
    //OSIntrMode irqState = OS_DisableInterrupts();

    timerLow = 0;
    timerHigh = 0;


    //OS_RestoreInterrupts(irqState);

    return (timerHigh << 16) | timerLow;
}

u64 Timer_GetCurrentTimestamp() {
    return CalculateCurrentTimestamp();
}

u64 Timer_TicksToMilliSeconds(u64 ticks) {
    return OS_TicksToMilliSeconds(ticks);
}

u64 Timer_TicksToSeconds(u64 ticks) {
    return OS_TicksToSeconds(ticks);
}
