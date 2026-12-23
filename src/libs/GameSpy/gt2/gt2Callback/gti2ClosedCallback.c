#include <nitro/types.h>
#include "w36/ht.h"

#pragma thumb on

BOOL gti2ClosedCallback(W36HtReq *r, s32 a1) {
    if (r == 0) {
        return TRUE;
    }
    if (r->cb3 == 0) {
        return TRUE;
    }
    r->busy++;
    r->conn->busy++;
    r->cb3(r, a1);
    r->busy--;
    r->conn->busy--;
    if (r->conn->pendingFree != 0 && r->conn->busy == 0) {
        gti2CloseSocket(r->conn);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
