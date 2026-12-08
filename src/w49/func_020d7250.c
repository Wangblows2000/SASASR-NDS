#include <nitro/types.h>
#include "w49/msgq.h"

#pragma thumb on

BOOL func_020d7250(W49MessageQueue *mq, void **msg, s32 flags) {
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
    func_020d8410(enabled);
    return TRUE;
}

#pragma thumb reset
