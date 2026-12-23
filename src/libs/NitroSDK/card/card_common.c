#include <nitro/types.h>
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/card/card_backup.h"
#include "libs/NitroSDK/card/card_pullOut.h"
#include "libs/NitroSDK/card/card_request.h"
#include "libs/NitroSDK/card/card_rom.h"
#include "libs/NitroSDK/card/card_task.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_boot_type.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_event.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"

typedef struct UnkSndWork_020c9494 UnkSndWork_020c9494;
typedef struct UnkTask_020c959c UnkTask_020c959c;

struct UnkSndWork_020c9494 {
    u32 f0;
    s32 initialized;
    u32 prio;
    u32 stackSize;
    u32 f10;
    u8 pad14[0x14];
    u8 thread[0xc0];
    u8 stack[0x400];
    u32 f4e8;
    u32 f4ec;
    u32 f4f0;
    u32 f4f4;
    u32 f4f8;
    u32 f4fc;
    u32 f500;
    u32 f504;
    s32 f508;
    u32 f50c;
};

struct UnkTask_020c959c {
    u8 pad0[0xc];
    u8 sub[0x34 - 0xc];
    void (*cb)(void *);
    void *arg;
    u8 pad3c[4];
};

#pragma thumb on

void CARDi_PollLockCondition(u8 *p0) {
    s32 t0 = ((s32 (*)())*(u32 *)((u8 *)p0 + 0x34))(*(u32 *)((u8 *)p0 + 0x38));
    if (t0 != 0) {
        OS_SignalEvent(p0, 1);
        return;
    }
    OS_SetVAlarm((OSiVAlarm *)((u8 *)p0 + 0xc), 0xc0, 0x107, (W49VAlarmHandler)(u32)CARDi_PollLockCondition, p0);
}

s32 CARDi_TryLockCardCondition(u8 *p0) {
    s32 t0 = ((s32 (*)())OS_TryLockCard)(*(u16 *)p0);
    if (t0 == 0) {
        return 1;
    }
    return 0;
}

void CARD_Init(void)
{
    UnkSndWork_020c9494 *w = (UnkSndWork_020c9494 *)&cardi_common;

    if (w->initialized) {
        return;
    }
    w->initialized = 1;
    if (OS_GetBootType() == 1) {
        MI_CpuCopy8((void *)0x02fffe00, (void *)0x02fffa80, 0x160);
    }
    w->f4fc = 0;
    w->f500 = 0;
    w->f504 = 0;
    w->f508 = -1;
    w->f50c = 0;
    w->f10 = 0x2400;
    w->stackSize = sizeof(w->stack);
    (*(u32 *)sRomStat_card_rom) = 0;
    w->prio = 4;
    CARDi_InitResourceLock();
    w->f4ec = 0;
    w->f4f0 = 0;
    w->f4f8 = 0;
    w->f4f4 = 0;
    OS_CreateThread((OSThread *)w->thread, CARDi_TaskThread, (u32)NULL, (u32)(w->stack + sizeof(w->stack)), sizeof(w->stack), w->prio);
    OS_WakeupThreadDirect(w->thread);
    CARDi_InitCommand();
    CARDi_InitRom();
    if (OS_GetBootType() == 1) {
        CARD_Enable(1);
    }
    CARD_InitPulledOutCallback();
}

s32 CARD_IsEnabled(void) {
    return *(u32 *)sCardEnableFlag_card_common;
}

void CARD_CheckEnabled(void) {
    s32 t0 = CARD_IsEnabled();
    if (t0 == 0) {
        OS_Terminate();
    }
}

void CARD_Enable(s32 p0) {
    *(u32 *)sCardEnableFlag_card_common = p0;
}

s32 CARD_GetResultCode(void) {
    return *(u32 *)*(u32 *)cardi_common;
}

s32 CARD_GetRomHeader(void) {
    return 0x2fffa80;
}

s32 CARD_GetOwnRomHeader(void) {
    return 0x2fffe00;
}

void CARD_LockRom(UnkArg_020c959c arg) {
    UnkTask_020c959c t;
    CARDi_LockResource(arg.id, 1);
    OS_InitEvent((u8 *)&t);
    OS_CreateVAlarm(t.sub);
    t.cb = ((void (*)(void *))CARDi_TryLockCardCondition);
    t.arg = &arg;
    CARDi_PollLockCondition((u8 *)&t);
    OS_WaitEventEx((CARDLockWait *)&t, 1, 0, 1);
}

void CARD_UnlockRom(s32 p0) {
    ((s32 (*)())OS_UnlockCard)();
    CARDi_UnlockResource(p0, 1);
}

void CARD_LockBackup(s32 p0) {
    CARDi_LockResource(p0, 2);
}

void CARD_UnlockBackup(s32 p0) {
    s32 t0 = ((s32 (*)())CARD_TryWaitBackupAsync)();
    if (t0 == 0) {
        CARD_WaitBackupAsync();
    }
    CARDi_UnlockResource(p0, 2);
}

#pragma thumb reset

#pragma optimization_level 2
#pragma thumb on

void CARDi_LockResource(s32 id, s32 mode) {
    UnkCard_02128940 *c = (UnkCard_02128940 *)&cardi_common;
    u32 en = OS_DisableInterrupts();
    if (c->lockId == id) {
        if (c->lockMode != mode) {
            OS_Terminate();
        }
    } else {
        while (c->lockId != -3) {
            OS_SleepThread((s32)c->queue);
        }
        c->lockId = id;
        c->lockMode = mode;
    }
    c->lockCount++;
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
#pragma optimization_level reset

/* card/backup command context at cardi_common */

#pragma thumb on

void CARDi_UnlockResource(s32 id, s32 mode) {
    UnkCard_02128940 *c = (UnkCard_02128940 *)&cardi_common;
    u32 en = OS_DisableInterrupts();
    if (c->lockId != id || c->lockCount == 0) {
        OS_Terminate();
    } else {
        if (c->lockMode != mode) {
            OS_Terminate();
        }
        if (--c->lockCount == 0) {
            c->lockId = -3;
            c->lockMode = 0;
            OS_WakeupThread((OSThreadQueue *)c->queue);
        }
    }
    OS_RestoreInterrupts(en);
}

s32 CARDi_GetAccessLevel(void) {
    s32 t0 = OS_GetBootType();
    if (t0 == 1) {
        return 7;
    }
    return 3;
}

void CARDi_WaitAsync(void) {
    CARDi_WaitTask((UnkCard_02128940 *)cardi_common, 0, 0, 0);
}

s32 CARDi_TryWaitAsync(void) {
    if ((4 & *(u32 *)((u8 *)cardi_common + 0x4)) == 0) {
        return 1;
    }
    return 0;
}

s32 CARDi_InitResourceLock(void) {
    *(u32 *)((u8 *)cardi_common + 0x14) = -3;
    *(u32 *)((u8 *)cardi_common + 0x18) = 0;
    *(u32 *)((u8 *)cardi_common + 0x24) = 0;
    *(u32 *)((u8 *)cardi_common + 0x20) = 0;
    *(u32 *)((u8 *)cardi_common + 0x1c) = 0;
    return 0;
}

void CARDi_InitCommand(void) {
    *(u32 *)cardi_common = (u32)cardi_arg;
    MIi_CpuClearFast(0, cardi_arg, 0x60);
    DC_FlushRange(cardi_arg, 0x60);
    PXI_SetFifoRecvCallback(0xb, (PxiCb)(u32)CARDi_OnFifoRecv);
}

#pragma thumb reset

