/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 WCMi_GetSystemWork();
s32 OS_RestoreInterrupts();
s32 MI_CpuFill8();

void WCM_ClearApList(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = WCMi_GetSystemWork();
    if (t1 == 0) {
        OS_RestoreInterrupts(t0);
        return;
    }
    s32 t2 = *(u32 *)((u8 *)t1 + 0x12c4);
    if (t2 != 0) {
        s32 t3 = *(u32 *)((u8 *)t1 + 0x12c8);
        if (t3 > 0) {
            MI_CpuFill8(t2, 0, t3, t2);
        }
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
