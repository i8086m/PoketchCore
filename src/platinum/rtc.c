#include "platinum/rtc.h"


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

void RTC_SetCurrentTime(uint32_t hour, uint32_t minute, uint32_t second) {
    sRTCState.time.hour = hour;
    sRTCState.time.minute = minute;
    sRTCState.time.second = second;
}

void RTC_SetCurrentData(uint32_t year, uint32_t month, uint32_t day, RTCWeek week) {
    sRTCState.date.year = year;
    sRTCState.date.month = month;
    sRTCState.date.day = day;
    sRTCState.date.week = week;
}
