#ifndef LIBS_NITROSDK_RTC_CONVERT_H
#define LIBS_NITROSDK_RTC_CONVERT_H

#include <nitro/types.h>
#include "base.h"

typedef struct RTCDate RTCDate;
typedef struct W187Date W187Date;

typedef enum RTCWeek {
    RTC_WEEK_SUNDAY = 0,
    RTC_WEEK_MONDAY = 1,
    RTC_WEEK_TUESDAY = 2,
    RTC_WEEK_WEDNESDAY = 3,
    RTC_WEEK_THURSDAY = 4,
    RTC_WEEK_FRIDAY = 5,
    RTC_WEEK_SATURDAY = 6,
    RTC_WEEK_MAX = 7
} RTCWeek;

struct RTCDate {
    /* 000 */ u32 year;  /* 0..99, from 2000 */
    /* 004 */ u32 month;  /* 1..12 */
    /* 008 */ u32 day;  /* 1..31 */
    /* 00c */ RTCWeek week;
};

struct W187Date {
    s32 year;
    s32 month;
    s32 day;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 data_02113cd8[];

s32 RTC_ConvertDateToDay(RTCDate *d);
s32 RTCi_ConvertTimeToSecond(u8 *p0);
s64 RTC_ConvertDateTimeToSecond(void *date, void *time);
s32 RTC_GetDayOfWeek(W187Date *d);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_RTC_CONVERT_H */
