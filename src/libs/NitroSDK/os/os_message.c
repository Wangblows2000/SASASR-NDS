#include <nitro/types.h>
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"

#pragma thumb on

void OS_InitMessageQueue(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = p1;
    *(u32 *)((u8 *)p0 + 0x14) = p2;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x1c) = 0;
}

#pragma thumb reset

#ifndef W49_THREAD_SYS
#define W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

BOOL OS_SendMessage(OSMessageQueue *mq, void *msg, s32 flags) {
    u32 enabled = OS_DisableInterrupts();
    s32 idx;
    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        OS_SleepThread((s32)&mq->queueSend);
    }
    idx = (mq->firstIndex + mq->usedCount) % mq->msgCount;
    mq->msgArray[idx] = msg;
    mq->usedCount++;
    OS_WakeupThread(&mq->queueReceive);
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

BOOL OS_ReceiveMessage(OSMessageQueue *mq, void **msg, s32 flags) {
    u32 enabled = OS_DisableInterrupts();
    while (mq->usedCount == 0) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        OS_SleepThread((s32)&mq->queueReceive);
    }
    if (msg) {
        *msg = mq->msgArray[mq->firstIndex];
    }
    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    mq->usedCount--;
    OS_WakeupThread(&mq->queueSend);
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

BOOL OS_JamMessage(OSMessageQueue *mq, void *msg, s32 flags) {
    u32 enabled = OS_DisableInterrupts();
    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        OS_SleepThread((s32)&mq->queueSend);
    }
    mq->firstIndex = (mq->firstIndex + mq->msgCount - 1) % mq->msgCount;
    mq->msgArray[mq->firstIndex] = msg;
    mq->usedCount++;
    OS_WakeupThread(&mq->queueReceive);
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

#pragma thumb reset

#ifndef W49_THREAD_SYS

/* OSi_ThreadInfo: thread info; OSi_SystemCallbackInSwitchThread is addressed as the base of the
   same .bss block, so fields past 0x1c alias OSi_ThreadInfo. */

#endif

#pragma thumb on

BOOL OS_ReadMessage(OSMessageQueue *mq, void **msg, s32 flags) {
    u32 enabled = OS_DisableInterrupts();
    while (mq->usedCount == 0) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        OS_SleepThread((s32)&mq->queueReceive);
    }
    if (msg) {
        *msg = mq->msgArray[mq->firstIndex];
    }
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

#pragma thumb reset

