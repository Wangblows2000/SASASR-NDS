#include <nitro/types.h>
#include "w187/rtc.h"

s32 RTC_GetDateTimeAsync(u32 a, u32 b, u32 c, u32 d);
void RtcGetResultCallback(void);
void RtcWaitBusy(void);

#pragma thumb on
s32 RTC_GetDateTime(u32 a, u32 b) {
    sInitialized_rtc_external.x24 = RTC_GetDateTimeAsync(a, b, (u32)RtcGetResultCallback, 0);
    if (sInitialized_rtc_external.x24 == 0) {
        RtcWaitBusy();
    }
    return sInitialized_rtc_external.x24;
}
#pragma thumb reset
