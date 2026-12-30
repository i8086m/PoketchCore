#pragma once


typedef enum RTCWeek {
    RTC_WEEK_SUNDAY = 0,
    RTC_WEEK_MONDAY,
    RTC_WEEK_TUESDAY,
    RTC_WEEK_WEDNESDAY,
    RTC_WEEK_THURSDAY,
    RTC_WEEK_FRIDAY,
    RTC_WEEK_SATURDAY,
    RTC_WEEK_MAX
} RTCWeek;


typedef struct RTCDate {
    u32 year;
    u32 month;
    u32 day;
    RTCWeek week;
} RTCDate;

typedef struct RTCTime {
    u32 hour;
    u32 minute;
    u32 second;
} RTCTime;


void RTC_GetCurrentTime(RTCTime *time);

void GetCurrentDate(RTCDate *date);

void RTC_SetCurrentTime(u32 hour, u32 minute, u32 second);

void RTC_SetCurrentData(u32 year, u32 month, u32 day, RTCWeek week);
