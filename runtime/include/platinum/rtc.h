#pragma once


#include "constants/rtc.h"
#include "nitro/rtc/api.h"


void RTC_GetCurrentTime(RTCTime *time);

void GetCurrentDate(RTCDate *date);

void RTC_SetCurrentTime(u32 hour, u32 minute, u32 second);

void RTC_SetCurrentData(u32 year, u32 month, u32 day, RTCWeek week);
