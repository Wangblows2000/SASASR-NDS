/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sWork_mb_wm[];
s32 OS_Terminate();
s32 MB_EndCore();
s32 OS_RestoreInterrupts();

void MB_EndToIdle(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)sWork_mb_wm + 0x10) + 0x1320);
    s32 t2 = *(u32 *)((u8 *)sWork_mb_wm + 0x10);
    if (t1 == 0) {
        OS_Terminate(t1, t2);
    }
    MB_EndCore();
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
