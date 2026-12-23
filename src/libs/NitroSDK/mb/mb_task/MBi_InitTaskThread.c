/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sTaskWork_mb_task[];
s32 MBi_InitTaskInfo();
void MBi_TaskThread();
s32 OS_CreateThread();
s32 OS_WakeupThreadDirect();
s32 OS_RestoreInterrupts();

void MBi_InitTaskThread(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)sTaskWork_mb_task;
    if (t1 == 0) {
        *(u32 *)sTaskWork_mb_task = p0;
        MBi_InitTaskInfo(((u8 *)p0 + 0xc4), t1);
        *(u32 *)((u8 *)p0 + 0xc0) = 0;
        OS_CreateThread(p0, (u32)MBi_TaskThread, p0, ((s32)((u8 *)p0 + 0xe4) + ((s32)((u8 *)p1 + -0xe4) & ~3)), ((s32)((u8 *)p1 + -0xe4) & ~3), 0);
        OS_WakeupThreadDirect(p0);
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
