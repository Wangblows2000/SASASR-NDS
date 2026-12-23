#include <nitro/types.h>
#include "w49/msgq.h"

#pragma thumb on

BOOL OS_JamMessage(W49MessageQueue *mq, void *msg, s32 flags) {
    u32 enabled = OS_DisableInterrupts();
    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        OS_SleepThread(&mq->queueSend);
    }
    mq->firstIndex = (mq->firstIndex + mq->msgCount - 1) % mq->msgCount;
    mq->msgArray[mq->firstIndex] = msg;
    mq->usedCount++;
    OS_WakeupThread(&mq->queueReceive);
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

#pragma thumb reset
