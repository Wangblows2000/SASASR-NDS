#include <nitro/types.h>
#include "w36/ht.h"

#pragma thumb on

BOOL gti2ReceivedCallback(W36HtReq *r, s32 a1, s32 a2, s32 a3) {
    if (r == 0) {
        return TRUE;
    }
    if (r->cb2 == 0) {
        return TRUE;
    }
    if (a2 == 0 || a1 == 0) {
        a1 = 0;
        a2 = 0;
    }
    r->busy++;
    r->conn->busy++;
    r->cb2(r, a1, a2, a3);
    r->busy--;
    r->conn->busy--;
    if (r->conn->pendingFree != 0 && r->conn->busy == 0) {
        gti2CloseSocket(r->conn);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
