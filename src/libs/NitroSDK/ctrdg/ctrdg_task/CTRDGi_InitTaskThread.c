/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sTaskWork_ctrdg_task[];
s32 CTRDGi_InitTaskInfo();
extern u8 sTaskInfo_ctrdg_task[];
void CTRDGi_TaskThread();
extern u8 __console_exit[];
s32 OS_CreateThread();
s32 OS_WakeupThreadDirect();
s32 OS_RestoreInterrupts();

void CTRDGi_InitTaskThread(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)sTaskWork_ctrdg_task;
    if (t1 == 0) {
        *(u32 *)sTaskWork_ctrdg_task = p0;
        CTRDGi_InitTaskInfo(((u8 *)p0 + 0xc4), t1);
        CTRDGi_InitTaskInfo(sTaskInfo_ctrdg_task);
        *(u32 *)((u8 *)p0 + 0xc0) = 0;
        OS_CreateThread(p0, (u32)CTRDGi_TaskThread, p0, __console_exit, 0x400, 0x14);
        OS_WakeupThreadDirect(p0);
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
