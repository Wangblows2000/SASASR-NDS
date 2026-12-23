#include <nitro/types.h>
#include "libs/NitroSDK/rtc/convert.h"

#pragma thumb on
s32 RTC_ConvertDateToDay(RTCDate *d) {
    u32 year = d->year;
    u32 month;
    u32 day;
    s32 days;
    if (year >= 100 || (month = d->month) < 1 || month > 12 || (day = d->day) < 1 || day > 31 ||
        d->week >= 7 || month < 1 || month > 12) {
        return -1;
    }
    days = day - 1 + data_02113cd8[month];
    if (month >= 3 && (year & 3) == 0) {
        days++;
    }
    days += year * 365;
    days += (year + 3) >> 2;
    return days;
}

s32 RTCi_ConvertTimeToSecond(u8 *p0) {
    return (*(u32 *)((u8 *)p0 + 0x8) + ((*(u32 *)((u8 *)p0 + 0x4) + (0x3c * *(u32 *)p0)) * 0x3c));
}

s64 RTC_ConvertDateTimeToSecond(void *date, void *time) {
    s32 days = RTC_ConvertDateToDay(date);
    s32 secs;
    if (days == -1) {
        return -1;
    }
    secs = RTCi_ConvertTimeToSecond(time);
    if (secs == -1) {
        return -1;
    }
    return (s64)((s64)days * 86400ULL) + secs;
}

s32 RTC_GetDayOfWeek(W187Date *d) {
    s32 month;
    s32 year;
    s32 day;
    s32 c, y;
    year = d->year + 2000;
    month = d->month - 2;
    day = d->day;
    if (month < 1) {
        month += 12;
        year--;
    }
    c = year / 100;
    y = year % 100;
    return (day + (month * 26 - 2) / 10 + y + y / 4 + c / 4 + c * 5) % 7;
}
#pragma thumb reset

