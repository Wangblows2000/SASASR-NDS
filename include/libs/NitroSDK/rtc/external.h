#ifndef LIBS_NITROSDK_RTC_EXTERNAL_H
#define LIBS_NITROSDK_RTC_EXTERNAL_H

#include <nitro/types.h>
#include "base.h"

typedef struct RTCRawAlarm RTCRawAlarm;
typedef struct RTCRawDate RTCRawDate;
typedef struct RTCRawStatus2 RTCRawStatus2;
typedef struct RTCRawTime RTCRawTime;

struct RTCRawAlarm {
    /* 000 */ u32 week : 3;
    /* 000 */ u32 pad_3 : 4;
    /* 000 */ u32 weekEnable : 1;
    /* 000 */ u32 hour : 6;
    /* 000 */ u32 pad_14 : 1;
    /* 000 */ u32 hourEnable : 1;
    /* 000 */ u32 minute : 7;
    /* 000 */ u32 minuteEnable : 1;
    /* 000 */ u32 pad_24 : 8;
};

struct RTCRawDate {
    /* 000 */ u32 year : 8;
    /* 000 */ u32 month : 5;
    /* 000 */ u32 pad_13 : 3;
    /* 000 */ u32 day : 6;
    /* 000 */ u32 pad_22 : 10;
};

struct RTCRawTime {
    /* 000 */ u32 hour : 6;
    /* 000 */ u32 pad_6 : 2;
    /* 000 */ u32 minute : 7;
    /* 000 */ u32 pad_15 : 1;
    /* 000 */ u32 second : 7;
    /* 000 */ u32 pad_23 : 9;
};

struct RTCRawStatus2 {
    /* 000 */ u16 intr1Mode : 4;  /* 4 = alarm 1 on, 0 = off */
    /* 000 */ u16 pad_4 : 2;
    /* 000 */ u16 intr2Mode : 1;  /* 1 = alarm 2 on */
    /* 000 */ u16 pad_7 : 9;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sInitialized_rtc_external[];
extern u32 sWork_rtc_external;

void RTC_Init(void);
s32 RTC_GetDateAsync(u32 a, u32 b, u32 c);
s32 RTC_GetDate(s32 p0);
s32 RTC_GetTimeAsync(u32 a, u32 b, u32 c);
s32 RTC_GetTime(s32 p0);
s32 RTC_GetDateTimeAsync(u32 a, u32 b, u32 c, u32 d);
s32 RTC_GetDateTime(u32 a, u32 b);
void RtcCommonCallback(u32 tag, u32 data, BOOL err);
u32 RtcBCD2HEX(u32 bcd);
void RtcGetResultCallback(s32 p0);
void RtcWaitBusy(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_RTC_EXTERNAL_H */
