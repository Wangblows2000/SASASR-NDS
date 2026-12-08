#include <nitro/types.h>
#include "w34/greq.h"

#pragma thumb on

s32 func_0209f2c4(void) {
    s32 i;
    s32 old;
    s32 newCount;
    W34GReq **p;
    for (i = 0; i < data_02121010.count; i++) {
        if (data_02121010.reqs[i]->inUse == 0) {
            return i;
        }
    }
    old = data_02121010.count;
    newCount = old + 4;
    p = (W34GReq **)func_0209c68c(data_02121010.reqs, newCount * 4);
    if (p == 0) {
        return -1;
    }
    data_02121010.reqs = p;
    for (i = old; i < newCount; i++) {
        data_02121010.reqs[i] = (W34GReq *)func_0209c67c(0x1b4);
        if (data_02121010.reqs[i] == 0) {
            for (i--; i >= old; i--) {
                func_0209c69c(data_02121010.reqs[i]);
            }
            return -1;
        }
        data_02121010.reqs[i]->inUse = 0;
    }
    data_02121010.count = newCount;
    return old;
}

#pragma thumb reset
