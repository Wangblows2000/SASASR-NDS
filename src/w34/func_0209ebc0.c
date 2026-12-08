#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

u32 func_020e378c(const char *s);
void *func_020e1294(void *dst, const void *src, u32 n);

BOOL func_0209ebc0(W34GBuf *b, const char *s, s32 n) {
    s32 newLen;
    if (b == 0) {
        return FALSE;
    }
    if (s == 0) {
        return FALSE;
    }
    if (n < 0) {
        return FALSE;
    }
    if (b->readOnly != 0) {
        return FALSE;
    }
    if (n == 0) {
        n = func_020e378c(s);
    }
    newLen = b->len + n;
    while (newLen >= b->cap) {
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
    func_020e1294(b->data + b->len, s, n);
    b->len = newLen;
    b->data[newLen] = 0;
    return TRUE;
}

#pragma thumb reset
