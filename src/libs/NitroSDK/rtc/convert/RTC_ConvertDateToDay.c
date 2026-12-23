#include <nitro/types.h>

typedef struct {
    u32 year;
    u32 month;
    u32 day;
    s32 week;
} W187Date;

extern s32 data_02113cd8[];

#pragma thumb on
s32 RTC_ConvertDateToDay(W187Date *d) {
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
#pragma thumb reset
