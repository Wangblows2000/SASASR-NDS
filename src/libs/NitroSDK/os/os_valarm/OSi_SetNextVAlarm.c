/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void OSi_VAlarmHandler();
s32 OS_SetIrqFunction();
s32 GX_SetVCountEqVal();
s32 OS_EnableIrqMask();

void OSi_SetNextVAlarm(s32 p0) {
    OS_SetIrqFunction(4, (u32)OSi_VAlarmHandler);
    s16 t0 = *(s16 *)((u8 *)p0 + 0x10);
    GX_SetVCountEqVal(t0);
    u16 t1 = *(volatile u16 *)0x4000004;
    *(volatile u16 *)0x4000004 = (0x20 | t1);
    OS_EnableIrqMask(4, t1, 0x4000004);
}

#pragma thumb reset
