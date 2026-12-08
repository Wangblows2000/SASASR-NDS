#include <nitro/types.h>
#include "w36/ht.h"

#pragma thumb on

BOOL func_020acf70(W36HtReq *r, s32 a1) {
    if (r == 0) {
        return TRUE;
    }
    if (r->cb4 == 0) {
        return TRUE;
    }
    r->busy++;
    r->conn->busy++;
    r->cb4(r, a1);
    r->busy--;
    r->conn->busy--;
    if (r->conn->pendingFree != 0 && r->conn->busy == 0) {
        func_020aeda4(r->conn);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
