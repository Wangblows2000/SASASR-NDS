#include <nitro/types.h>
#include "w49/msgq.h"

#pragma thumb on

BOOL func_020d71f0(W49MessageQueue *mq, void *msg, s32 flags) {
    u32 enabled = func_020d83fc();
    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & 1)) {
            func_020d8410(enabled);
            return FALSE;
        }
        func_020d6d2c(&mq->queueSend);
    }
    mq->firstIndex = (mq->firstIndex + mq->msgCount - 1) % mq->msgCount;
    mq->msgArray[mq->firstIndex] = msg;
    mq->usedCount++;
    func_020d6d60(&mq->queueReceive);
    func_020d8410(enabled);
    return TRUE;
}

#pragma thumb reset
