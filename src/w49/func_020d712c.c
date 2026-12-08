#include <nitro/types.h>
#include "w49/msgq.h"

#pragma thumb on

BOOL func_020d712c(W49MessageQueue *mq, void *msg, s32 flags) {
    u32 enabled = func_020d83fc();
    s32 idx;
    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & 1)) {
            func_020d8410(enabled);
            return FALSE;
        }
        func_020d6d2c(&mq->queueSend);
    }
    idx = (mq->firstIndex + mq->usedCount) % mq->msgCount;
    mq->msgArray[idx] = msg;
    mq->usedCount++;
    func_020d6d60(&mq->queueReceive);
    func_020d8410(enabled);
    return TRUE;
}

#pragma thumb reset
