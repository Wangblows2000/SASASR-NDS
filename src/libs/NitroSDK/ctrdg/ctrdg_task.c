#include <nitro/types.h>
#include "libs/NitroSDK/ctrdg/ctrdg_task.h"
#include "libs/MSL/arm/abort_exit.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"

#pragma thumb on

void CTRDGi_InitTaskThread(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)&sTaskWork_ctrdg_task);
    if (t1 == 0) {
        *(u32 *)((u8 *)&sTaskWork_ctrdg_task) = p0;
        ((s32 (*)())CTRDGi_InitTaskInfo)(((u8 *)p0 + 0xc4), t1);
        ((s32 (*)())CTRDGi_InitTaskInfo)(sTaskInfo_ctrdg_task);
        *(u32 *)((u8 *)p0 + 0xc0) = 0;
        OS_CreateThread((OSThread *)p0, (u32)CTRDGi_TaskThread, p0, (u32)((u8 *)&__console_exit), 0x400, 0x14);
        OS_WakeupThreadDirect((u8 *)p0);
    }
    OS_RestoreInterrupts(t0);
}

void CTRDGi_InitTaskInfo(s32 p0) {
    MI_CpuFill8((void *)p0, 0, 0x24);
}

void CTRDGi_TaskThread(UnkStruct_020e05a8 *p) {
    UnkTask_020e05a8 t;
    u32 e;
    void (*cb)(UnkTask_020e05a8 *t);

    for (;;) {
        MI_CpuFill8(&t, 0, sizeof(t));
        e = OS_DisableInterrupts();
        while (p->cur == NULL) {
            OS_SleepThread((s32)NULL);
        }
        t = *p->cur;
        OS_RestoreInterrupts(e);
        if (t.func != NULL) {
            t.result = t.func(&t);
        }
        e = OS_DisableInterrupts();
        cb = t.callback;
        data_0212c4ec[6] = 0;
        if (cb != NULL) {
            cb(&t);
        }
        if (sTaskWork_ctrdg_task == 0) {
            break;
        }
        p->cur = NULL;
        OS_RestoreInterrupts(e);
    }
    OS_ExitThread();
}
#pragma thumb reset

