#include <nitro/types.h>
#include "w34/greq.h"

#pragma thumb on

void ghiEnumConnections(void (*fn)(W34GReq *r)) {
    s32 i;
    if (sGhiConnectionTable.active <= 0) {
        return;
    }
    ghiLock();
    for (i = 0; i < sGhiConnectionTable.count; i++) {
        if (sGhiConnectionTable.reqs[i]->inUse != 0) {
            fn(sGhiConnectionTable.reqs[i]);
        }
    }
    ghiUnlock();
}

#pragma thumb reset
