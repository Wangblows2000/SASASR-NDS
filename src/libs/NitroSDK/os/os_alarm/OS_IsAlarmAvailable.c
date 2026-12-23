/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_UseAlarm[];

s32 OS_IsAlarmAvailable(void) {
    return *(u16 *)OSi_UseAlarm;
}

#pragma thumb reset
