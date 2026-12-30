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
    uint32_t year;
    uint32_t month;
    uint32_t day;
    RTCWeek week;
} RTCDate;

typedef struct RTCTime {
    uint32_t hour;
    uint32_t minute;
    uint32_t second;
} RTCTime;


void RTC_GetCurrentTime(RTCTime *time);

void GetCurrentDate(RTCDate *date);

void RTC_SetCurrentTime(uint32_t hour, uint32_t minute, uint32_t second);

void RTC_SetCurrentData(uint32_t year, uint32_t month, uint32_t day, RTCWeek week);
