#include <nitro/types.h>
#include "w34/greq.h"

#pragma thumb on

s32 ghiFindFreeSlot(void) {
    s32 i;
    s32 old;
    s32 newCount;
    W34GReq **p;
    for (i = 0; i < sGhiConnectionTable.count; i++) {
        if (sGhiConnectionTable.reqs[i]->inUse == 0) {
            return i;
        }
    }
    old = sGhiConnectionTable.count;
    newCount = old + 4;
    p = (W34GReq **)gsirealloc(sGhiConnectionTable.reqs, newCount * 4);
    if (p == 0) {
        return -1;
    }
    sGhiConnectionTable.reqs = p;
    for (i = old; i < newCount; i++) {
        sGhiConnectionTable.reqs[i] = (W34GReq *)gsimalloc(0x1b4);
        if (sGhiConnectionTable.reqs[i] == 0) {
            for (i--; i >= old; i--) {
                gsifree(sGhiConnectionTable.reqs[i]);
            }
            return -1;
        }
        sGhiConnectionTable.reqs[i]->inUse = 0;
    }
    sGhiConnectionTable.count = newCount;
    return old;
}

#pragma thumb reset
