/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_CancelAlarm();

void OSi_CancelThreadAlarmForSleep(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xb0);
    if (t0 != 0) {
        OS_CancelAlarm(t0);
    }
}

#pragma thumb reset
