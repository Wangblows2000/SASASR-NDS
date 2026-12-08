#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

void *func_020e1294(void *dst, const void *src, u32 n);

BOOL func_0209eee8(W34GBuf *b, void *dst, s32 n) {
    if (n == 0) {
        return TRUE;
    }
    if (b->len < n) {
        return FALSE;
    }
    func_020e1294(dst, b->data + b->pos, n);
    b->pos += n;
    return TRUE;
}

#pragma thumb reset
