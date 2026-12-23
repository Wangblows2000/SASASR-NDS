/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_SignalEvent();
s32 OS_SetVAlarm();

void CARDi_PollLockCondition(u8 *p0) {
    s32 t0 = ((s32 (*)())*(u32 *)((u8 *)p0 + 0x34))(*(u32 *)((u8 *)p0 + 0x38));
    if (t0 != 0) {
        OS_SignalEvent(p0, 1);
        return;
    }
    OS_SetVAlarm(((u8 *)p0 + 0xc), 0xc0, 0x107, (u32)CARDi_PollLockCondition, p0);
}

#pragma thumb reset
