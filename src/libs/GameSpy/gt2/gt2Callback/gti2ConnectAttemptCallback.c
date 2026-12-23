#include <nitro/types.h>
#include "w36/ht.h"

#pragma thumb on

BOOL gti2ConnectAttemptCallback(W36HtConn *o, W36HtReq *r, s32 a2, s32 a3, s32 x, s32 y, s32 z) {
    if (o == 0 || r == 0) {
        return TRUE;
    }
    if (o->onData == 0) {
        return TRUE;
    }
    if (z == 0 || y == 0) {
        y = 0;
        z = 0;
    }
    o->busy++;
    r->busy++;
    o->onData(o, r, a2, a3, x, y, z);
    o->busy--;
    r->busy--;
    if (o->pendingFree != 0 && o->busy == 0) {
        gti2CloseSocket(o);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
