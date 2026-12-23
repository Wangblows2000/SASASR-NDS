#include <nitro/types.h>
#include "w34/greq.h"

#pragma thumb on

void ghiEnumConnections(void (*fn)(W34GReq *r));
void ghiFreeConnection(W34GReq *r);

void ghiCleanupConnections(void) {
    s32 i;
    if (sGhiConnectionTable.reqs != 0) {
        ghiEnumConnections(ghiFreeConnection);
        for (i = 0; i < sGhiConnectionTable.count; i++) {
            gsifree(sGhiConnectionTable.reqs[i]);
        }
        gsifree(sGhiConnectionTable.reqs);
        sGhiConnectionTable.reqs = 0;
        sGhiConnectionTable.count = 0;
        sGhiConnectionTable.active = 0;
    }
}

#pragma thumb reset
