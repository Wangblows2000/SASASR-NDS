#include <nitro/types.h>
#include "w36/ht.h"

#pragma thumb on

BOOL gti2ConnectedCallback(W36HtReq *r, s32 a1, s32 a2, s32 a3) {
    if (r == 0) {
        return TRUE;
    }
    r->state = a1;
    if (r->cb == 0) {
        return TRUE;
    }
    if (a3 == 0 || a2 == 0) {
        a2 = 0;
        a3 = 0;
    }
    r->busy++;
    r->conn->busy++;
    r->cb(r, a1, a2, a3);
    r->busy--;
    r->conn->busy--;
    if (r->conn->pendingFree != 0 && r->conn->busy == 0) {
        gti2CloseSocket(r->conn);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
