/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_WakeupThreadDirect();

void OSi_SleepAlarmCallback(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    *(u32 *)p0 = 0;
    *(u32 *)(t0 + 0xb0) = 0;
    OS_WakeupThreadDirect(t0, 0, t0);
}

#pragma thumb reset
