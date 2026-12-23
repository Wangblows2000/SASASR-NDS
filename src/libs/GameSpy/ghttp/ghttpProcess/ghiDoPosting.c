#include <nitro/types.h>
#include "w34/hconn.h"

#pragma thumb on

extern char data_0210fdfc[];

s32 ghiPostDoPosting(W34HConn *c);
void ghiPostCleanupState(W34HConn *c);
s32 GSISocketSelect(s32 sock, s32 *rd, s32 *wr, s32 *ex);
void ghiCallPostCallback(W34HConn *c);

void ghiDoPosting(W34HConn *c) {
    s32 old;
    s32 rc;
    s32 rd;
    gsDebugFormat(8, 3, 0x10, data_0210fdfc);
    old = c->sent;
    rc = ghiPostDoPosting(c);
    if (rc == 0) {
        rd = 0;
        ghiPostCleanupState(c);
        if (GSISocketSelect(c->sock, &rd, 0, 0) == 1 && rd != 0) {
            c->state = 8;
            ghiCallProgressCallback(c, 0, 0);
        }
        return;
    }
    if (rc == 3) {
        c->unk17C = 0;
        return;
    }
    if (old != c->sent) {
        ghiCallPostCallback(c);
    }
    if (rc == 1) {
        ghiPostCleanupState(c);
        c->unk180 = 1;
        c->state = 7;
        ghiCallProgressCallback(c, 0, 0);
    }
}

#pragma thumb reset
