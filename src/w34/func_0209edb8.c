#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

BOOL func_0209edb8(W34GBuf *b, char c) {
    if (b == 0) {
        return FALSE;
    }
    if (b->readOnly != 0) {
        return FALSE;
    }
    if (b->len + 1 >= b->cap) {
        if (b->fixed != 0) {
            b->conn->failed = 1;
            b->conn->err = 2;
            return FALSE;
        }
        if (!func_0209eaa8(b, b->growBy)) {
            b->conn->failed = 1;
            b->conn->err = 1;
            return FALSE;
        }
    }
    b->data[b->len] = c;
    b->len++;
    b->data[b->len] = 0;
    return TRUE;
}

#pragma thumb reset
