/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void RtcGetResultCallback();
s32 RTC_GetTimeAsync();
extern u8 sInitialized_rtc_external[];
s32 RtcWaitBusy();

s32 RTC_GetTime(s32 p0) {
    s32 t0 = RTC_GetTimeAsync(p0, (u32)RtcGetResultCallback, 0);
    *(u32 *)((u8 *)sInitialized_rtc_external + 0x24) = t0;
    if (t0 == 0) {
        RtcWaitBusy(t0, sInitialized_rtc_external);
    }
    return *(u32 *)((u8 *)sInitialized_rtc_external + 0x24);
}

#pragma thumb reset
