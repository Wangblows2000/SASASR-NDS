#include <nitro/types.h>
#include "w49/msgq.h"

#pragma thumb on

BOOL OS_SendMessage(W49MessageQueue *mq, void *msg, s32 flags) {
    u32 enabled = OS_DisableInterrupts();
    s32 idx;
    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        OS_SleepThread(&mq->queueSend);
    }
    idx = (mq->firstIndex + mq->usedCount) % mq->msgCount;
    mq->msgArray[idx] = msg;
    mq->usedCount++;
    OS_WakeupThread(&mq->queueReceive);
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

#pragma thumb reset
