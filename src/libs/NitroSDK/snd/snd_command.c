#include <nitro/types.h>
#include "libs/NitroSDK/snd/snd_command.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_emulator.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroSDK/snd/snd_alarm.h"
#include "libs/NitroSDK/snd/snd_work.h"

#pragma optimization_level 2
#pragma thumb on
void SND_CommandInit(void) {
    s32 i;
    SNDCommand *p;
    InitPXI_snd_command();
    p = sCommandArray;
    sWork_snd_command.freeList = p;
    for (i = 0; i < 255; i++) { sCommandArray[i].next = &sCommandArray[i + 1]; }
    sCommandArray[255].next = NULL;
    sWork_snd_command.freeListEnd = &sCommandArray[255];
    sWork_snd_command.reserveList = NULL;
    sWork_snd_command.reserveListEnd = NULL;
    sWork_snd_command.waitingListCount = 0;
    sWork_snd_command.waitingQueueRead = 0;
    sWork_snd_command.waitingQueueWrite = 0;
    sWork_snd_command.currentTag = 1;
    sWork_snd_command.finishedTag = 0;
    (*(u32 * *)SNDi_SharedWork) = sSharedWork;
    ((void (*)(void))SNDi_InitSharedWork)();
    {
        SNDCommand *cmd = SND_AllocCommand(1);
        if (cmd != NULL) {
            cmd->id = 0x1d;
            cmd->arg[0] = (u32)(*(u32 * *)SNDi_SharedWork);
            SND_PushCommand(cmd);
            SND_FlushCommand(1);
        }
    }
}
#pragma thumb reset
#pragma optimization_level reset

#pragma thumb on
SNDCommand *SND_RecvCommandReply(u32 flags) {
    SNDCommand *cmd;
    SNDCommand *tail;
    u32 e = OS_DisableInterrupts();
    if (flags & 1) {
        while (SNDi_GetFinishedCommandTag() == sWork_snd_command.finishedTag) {
            OS_RestoreInterrupts(e);
            OS_SpinWaitSysCycles(50);
            e = OS_DisableInterrupts();
        }
    } else if (SNDi_GetFinishedCommandTag() == sWork_snd_command.finishedTag) {
        OS_RestoreInterrupts(e);
        return NULL;
    }
    cmd = (SNDCommand *)sWaitingCommandListQueue[sWork_snd_command.waitingQueueRead];
    if (++sWork_snd_command.waitingQueueRead > 8) {
        sWork_snd_command.waitingQueueRead = 0;
    }
    tail = cmd;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    if (sWork_snd_command.freeListEnd != NULL) {
        sWork_snd_command.freeListEnd->next = cmd;
    } else {
        sWork_snd_command.freeList = cmd;
    }
    sWork_snd_command.freeListEnd = tail;
    sWork_snd_command.waitingListCount--;
    sWork_snd_command.finishedTag++;
    OS_RestoreInterrupts(e);
    return cmd;
}

SNDCommand *SND_AllocCommand(u32 flags) {
    SNDCommand *cmd;
    if (!IsCommandAvailable()) {
        return NULL;
    }
    cmd = (SNDCommand *)AllocCommand();
    if (cmd != NULL) {
        return cmd;
    }
    if (!(flags & 1)) {
        return NULL;
    }
    if (SND_CountWaitingCommand() > 0) {
        do {
        } while (SND_RecvCommandReply(0) != NULL);
        cmd = (SNDCommand *)AllocCommand();
        if (cmd != NULL) {
            return cmd;
        }
    } else {
        SND_FlushCommand(1);
    }
    RequestCommandProc();
    do {
        SND_RecvCommandReply(1);
        cmd = (SNDCommand *)AllocCommand();
    } while (cmd == NULL);
    return cmd;
}

/* Appends cmd to the reserve list. The tail store is written in both arms: the
 * compiler merges it, and the extra use keeps the work pointer live over the join. */
void SND_PushCommand(SNDCommand *cmd) {
    u32 e = OS_DisableInterrupts();
    if (sWork_snd_command.reserveListEnd == NULL) {
        sWork_snd_command.reserveList = cmd;
        sWork_snd_command.reserveListEnd = cmd;
    } else {
        sWork_snd_command.reserveListEnd->next = cmd;
        sWork_snd_command.reserveListEnd = cmd;
    }
    cmd->next = NULL;
    OS_RestoreInterrupts(e);
}

BOOL SND_FlushCommand(u32 flags) {
    SNDCommandWork *st;
    u32 e = OS_DisableInterrupts();

    st = &sWork_snd_command;

    if (st->reserveList == 0) {
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    if (st->waitingListCount >= 8) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        do {
            SND_RecvCommandReply(1);
        } while (st->waitingListCount >= 8);
        if (st->reserveList == 0) {
            OS_RestoreInterrupts(e);
            return TRUE;
        }
    }
    DC_FlushRange(sCommandArray, 0x1800);
    if (PXI_SendWordByFifo(7, (u32)st->reserveList, 0) < 0) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        while (st->waitingListCount >= 8 || PXI_SendWordByFifo(7, (u32)st->reserveList, 0) < 0) {
            OS_RestoreInterrupts(e);
            SND_RecvCommandReply(0);
            e = OS_DisableInterrupts();
            DC_FlushRange(sCommandArray, 0x1800);
            if (st->reserveList == 0) {
                OS_RestoreInterrupts(e);
                return TRUE;
            }
        }
    }
    sWaitingCommandListQueue[st->waitingQueueWrite] = (u32)st->reserveList;
    if (++st->waitingQueueWrite > 8) {
        st->waitingQueueWrite = 0;
    }
    st->reserveList = 0;
    st->reserveListEnd = 0;
    st->waitingListCount++;
    st->currentTag++;
    OS_RestoreInterrupts(e);
    if (flags & 2) {
        RequestCommandProc();
    }
    return TRUE;
}

void SND_WaitForCommandProc(u32 tag) {
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }
    while (SND_RecvCommandReply(0) != NULL) {
    }
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }
    RequestCommandProc();
    if (SND_IsFinishedCommandTag(tag)) {
        return;
    }
    do {
        SND_RecvCommandReply(1);
    } while (!SND_IsFinishedCommandTag(tag));
}

s32 SND_GetCurrentCommandTag(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 v1;
    if (*(u32 *)((u8 *)((u8 *)&sWork_snd_command) + 0x8) == 0) {
        v1 = *(u32 *)((u8 *)((u8 *)&sWork_snd_command) + 0x4);
    } else {
        v1 = *(u32 *)((u8 *)((u8 *)&sWork_snd_command) + 0x20);
    }
    OS_RestoreInterrupts(t0);
    return v1;
}

BOOL SND_IsFinishedCommandTag(u32 tag) {
    BOOL r;
    u32 e = OS_DisableInterrupts();
    if (tag > sWork_snd_command.finishedTag) {
        if (tag - sWork_snd_command.finishedTag < 0x80000000) r = FALSE; else r = TRUE;
    } else {
        if (sWork_snd_command.finishedTag - tag < 0x80000000) r = TRUE; else r = FALSE;
    }
    OS_RestoreInterrupts(e);
    return r;
}

s32 SND_CountFreeCommand(void) {
    SNDCommand *p;
    s32 n;
    u32 e = OS_DisableInterrupts();
    n = 0;
    for (p = sWork_snd_command.freeList; p != NULL; p = p->next) {
        n++;
    }
    OS_RestoreInterrupts(e);
    return n;
}

s32 SND_CountReservedCommand(void) {
    SNDCommand *p;
    s32 n;
    u32 e = OS_DisableInterrupts();
    n = 0;
    for (p = sWork_snd_command.reserveList; p != NULL; p = p->next) {
        n++;
    }
    OS_RestoreInterrupts(e);
    return n;
}

s32 SND_CountWaitingCommand(void) {
    s32 t0 = SND_CountFreeCommand();
    s32 t1 = SND_CountReservedCommand();
    return ((0x100 - t0) - t1);
}

void PxiFifoCallback_snd_command(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    SNDi_CallAlarmHandler(p1);
    OS_RestoreInterrupts(t0);
}

void InitPXI_snd_command(void) {
    ((void (*)(u32, void (*)(void)))PXI_SetFifoRecvCallback)(7, ((void (*)(void))PxiFifoCallback_snd_command));
    if (!IsCommandAvailable()) {
        return;
    }
    while (!PXI_IsCallbackReady(7, 1)) {
        OS_SpinWaitSysCycles(50);
    }
}

void RequestCommandProc(void) {
    while (PXI_SendWordByFifo(7, 0, 0) < 0) {
    }
}

s32 AllocCommand(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)&sWork_snd_command);
    if (t1 == 0) {
        ((s32 (*)())OS_RestoreInterrupts)(t0, ((u8 *)&sWork_snd_command));
        return 0;
    }
    s32 t2 = *(u32 *)t1;
    *(u32 *)((u8 *)&sWork_snd_command) = t2;
    if (t2 == 0) {
        *(u32 *)((u8 *)((u8 *)&sWork_snd_command) + 0x10) = 0;
    }
    ((s32 (*)())OS_RestoreInterrupts)(t0);
    return t1;
}

s32 IsCommandAvailable(void) {
    s32 t0 = OS_IsRunOnEmulator();
    if (t0 == 0) {
        return 1;
    }
    s32 t1 = ((s32 (*)())OS_DisableInterrupts)(t0);
    *(volatile u32 *)0x4fff200 = 0x10;
    s32 t2 = *(volatile u32 *)0x4fff200;
    ((s32 (*)())OS_RestoreInterrupts)(t1, 0x4fff200, 0x10);
    s32 v3 = 1;
    if (t2 == 0) {
        v3 = 0;
    }
    return v3;
}

#pragma thumb reset

