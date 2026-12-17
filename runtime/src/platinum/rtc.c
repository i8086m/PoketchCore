#include "rtc.h"


typedef struct {
    RTCDate date;
    RTCTime time;
} RTCState;

static RTCState sRTCState;

void RTC_GetCurrentTime(RTCTime *time) {
    *time = sRTCState.time;
}

void GetCurrentDate(RTCDate *date) {
    *date = sRTCState.date;
}
