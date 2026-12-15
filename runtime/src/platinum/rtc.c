#include "rtc.h"


typedef struct {
    RTCDate date;
    RTCTime time;
} RTCState;

static RTCState sRTCState;

void RTC_GetCurrentTime(RTCTime *time) {
    GF_ASSERT(sRTCState.valid == 1);
    *time = sRTCState.time;
}

void GetCurrentDate(RTCDate *date) {
    GF_ASSERT(sRTCState.valid == 1);
    *date = sRTCState.date;
}
