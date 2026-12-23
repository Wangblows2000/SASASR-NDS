#include <nitro/types.h>
#include "w34/greq.h"

#pragma thumb on

W34GReq *ghiRequestToConnection(s32 id) {
    W34GReq *r;
    ghiLock();
    if (id < 0 || id >= sGhiConnectionTable.count) {
        ghiUnlock();
        return 0;
    }
    r = sGhiConnectionTable.reqs[id];
    if (r->inUse == 0) {
        r = 0;
    }
    ghiUnlock();
    return r;
}

#pragma thumb reset
