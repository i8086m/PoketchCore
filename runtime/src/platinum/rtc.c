#include "rtc.h"


typedef struct {
    RTCDate date;
    RTCTime time;
} RTCState;


static RTCState sRTCState = {
    .time.hour = 12,
    .time.minute = 00,
    .time.second = 00,
    .date.day = 1,
    .date.month = 1,
    .date.year = 2008,
    .date.week = RTC_WEEK_TUESDAY,
};

void RTC_GetCurrentTime(RTCTime *time) {
    *time = sRTCState.time;
}

void GetCurrentDate(RTCDate *date) {
    *date = sRTCState.date;
}
