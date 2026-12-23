#include <nitro/types.h>

s32 RTC_ConvertDateToDay(void *date);
s32 RTCi_ConvertTimeToSecond(void *time);

#pragma thumb on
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
#pragma thumb reset
