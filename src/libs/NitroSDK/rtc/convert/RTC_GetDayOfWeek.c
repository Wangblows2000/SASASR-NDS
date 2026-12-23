#include <nitro/types.h>

typedef struct {
    s32 year;
    s32 month;
    s32 day;
} W187Date;

#pragma thumb on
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
