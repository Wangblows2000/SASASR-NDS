#include <nitro/types.h>
#include "w34/greq.h"

#pragma thumb on

void func_0209f618(void (*fn)(W34GReq *r)) {
    s32 i;
    if (data_02121010.active <= 0) {
        return;
    }
    func_0209efe4();
    for (i = 0; i < data_02121010.count; i++) {
        if (data_02121010.reqs[i]->inUse != 0) {
            fn(data_02121010.reqs[i]);
        }
    }
    func_0209efe8();
}

#pragma thumb reset
