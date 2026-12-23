/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 OSi_SystemCallbackInSwitchThread[];
s32 OS_RestoreInterrupts();

s32 OS_DisableScheduler(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x4);
    s32 v2 = -1;
    s32 v3;
    if ((u32)t1 < (u32)-1) {
        *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x4) = (t1 + 0x1);
        v2 = (t1 + 0x1);
        v3 = t1;
    }
    OS_RestoreInterrupts(t0, v2);
    return v3;
}

#pragma thumb reset
