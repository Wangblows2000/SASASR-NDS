#include <nitro/types.h>
#include "w187/rtc.h"

BOOL RTCi_ReadRawDateTimeAsync(void);

#pragma thumb on
s32 RTC_GetDateTimeAsync(u32 a, u32 b, u32 c, u32 d) {
    u32 e = OS_DisableInterrupts();
    if (sInitialized_rtc_external.busy) {
        OS_RestoreInterrupts(e);
        return 1;
    }
    sInitialized_rtc_external.busy = 1;
    OS_RestoreInterrupts(e);
    sInitialized_rtc_external.x18 = 2;
    sInitialized_rtc_external.x1c = 0;
    sInitialized_rtc_external.xc = a;
    sInitialized_rtc_external.x10 = b;
    sInitialized_rtc_external.x8 = c;
    sInitialized_rtc_external.x14 = d;
    if (RTCi_ReadRawDateTimeAsync()) {
        return 0;
    }
    sInitialized_rtc_external.busy = 0;
    return 3;
}
#pragma thumb reset
