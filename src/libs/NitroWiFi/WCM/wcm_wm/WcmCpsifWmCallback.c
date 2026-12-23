/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WCMi_GetCpsifWork();
s32 WCMi_ResetKeepAliveAlarm();
s32 OS_WakeupThread();

void WcmCpsifWmCallback(u8 *p0) {
    s32 t0 = WCMi_GetCpsifWork();
    if (*(u16 *)p0 == 0x12) {
        *(u16 *)((u8 *)t0 + 0x24) = *(u16 *)((u8 *)p0 + 0x2);
        s32 t1 = *(u16 *)((u8 *)p0 + 0x2);
        if (t1 == 0) {
            WCMi_ResetKeepAliveAlarm(t1);
        }
        OS_WakeupThread((t0 + 0x4));
    }
}

#pragma thumb reset
