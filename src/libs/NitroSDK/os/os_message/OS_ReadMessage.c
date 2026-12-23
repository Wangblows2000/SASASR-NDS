#include <nitro/types.h>
#include "w49/msgq.h"

#pragma thumb on

BOOL OS_ReadMessage(W49MessageQueue *mq, void **msg, s32 flags) {
    u32 enabled = OS_DisableInterrupts();
    while (mq->usedCount == 0) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(enabled);
            return FALSE;
        }
        OS_SleepThread(&mq->queueReceive);
    }
    if (msg) {
        *msg = mq->msgArray[mq->firstIndex];
    }
    OS_RestoreInterrupts(enabled);
    return TRUE;
}

#pragma thumb reset
