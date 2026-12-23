/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 OS_RestoreInterrupts();
extern u8 OSi_UseAlarm[];
s32 OSi_SetTimer();

void OS_CancelAlarm(u8 *p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)p0;
    if (t1 == 0) {
        OS_RestoreInterrupts(t0, t1);
        return;
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
    if (t2 == 0) {
        *(u32 *)((u8 *)OSi_UseAlarm + 0x8) = *(u32 *)((u8 *)p0 + 0x14);
    } else {
        *(u32 *)((u8 *)t2 + 0x14) = *(u32 *)((u8 *)p0 + 0x14);
    }
    s32 t3 = *(u32 *)((u8 *)p0 + 0x14);
    if (t3 != 0) {
        *(u32 *)((u8 *)t3 + 0x18) = t2;
    } else {
        *(u32 *)((u8 *)OSi_UseAlarm + 0x4) = t2;
        if (t2 != 0) {
            OSi_SetTimer(t2, OSi_UseAlarm);
        }
    }
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x1c) = 0;
    *(u32 *)((u8 *)p0 + 0x20) = 0;
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
