#include <nitro/types.h>
#include "w49/thread.h"

u32 func_020d8460(void);
W49Thread *func_020d6dc4(void);
BOOL func_020d7034(W49Thread *t);
void func_020d7080(W49Thread *t);

#pragma thumb on

void func_020d69b0(void) {
    W49Thread *cur;
    W49Thread *next;
    W49ThreadInfo *info;
    if (data_02129708.rescheduleCount != 0) {
        return;
    }
    info = &data_02129724;
    if (data_02129708.info.irqDepth != 0 || func_020d8460() == 0x12) {
        info->isNeedRescheduling = TRUE;
        return;
    }
    cur = *data_02129708.currentPtr;
    next = func_020d6dc4();
    if (cur == next || !next) {
        return;
    }
    if (cur->state != 2 && func_020d7034(cur)) {
        return;
    }
    if (data_02129708.switchCallback) {
        data_02129708.switchCallback(cur, next);
    }
    if (info->switchCallback) {
        info->switchCallback(cur, next);
    }
    data_02129708.info.current = next;
    func_020d7080(next);
}

#pragma thumb reset
