/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 MBi_IsTaskAvailable();
extern u8 sTaskWork_mb_task[];
s32 MBi_SetTask();
s32 OS_RestoreInterrupts();

void MBi_EndTaskThread(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = MBi_IsTaskAvailable();
    if (t1 != 0) {
        MBi_SetTask((*(u32 *)sTaskWork_mb_task + 0xc4), 0, p0, 0);
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
