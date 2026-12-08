#include <nitro/types.h>
#include "w49/msgq.h"

#pragma thumb on

BOOL func_020d7188(W49MessageQueue *mq, void **msg, s32 flags) {
    u32 enabled = func_020d83fc();
    while (mq->usedCount == 0) {
        if (!(flags & 1)) {
            func_020d8410(enabled);
            return FALSE;
        }
        func_020d6d2c(&mq->queueReceive);
    }
    if (msg) {
        *msg = mq->msgArray[mq->firstIndex];
    }
    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    mq->usedCount--;
    func_020d6d60(&mq->queueSend);
    func_020d8410(enabled);
    return TRUE;
}

#pragma thumb reset
