#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 year; u32 month; u32 day; u32 week; } UnkStruct_RTCDate;
typedef struct { u32 hour; u32 minute; u32 second; } UnkStruct_RTCTime;
void RTC_GetDate(UnkStruct_RTCDate *d);
void RTC_GetTime(UnkStruct_RTCTime *t);
u32 RTC_ConvertDateTimeToSecond(UnkStruct_RTCDate *d, UnkStruct_RTCTime *t);

u32 date2sec(void) {
    UnkStruct_RTCDate date;
    UnkStruct_RTCTime time;
    RTC_GetDate(&date);
    RTC_GetTime(&time);
    return RTC_ConvertDateTimeToSecond(&date, &time) + 0x386d4380;
}

#pragma thumb reset
