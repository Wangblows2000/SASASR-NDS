#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

void *memcpy(void *dst, const void *src, u32 n);

BOOL ghiReadDataFromBufferFixed(W34GBuf *b, void *dst, s32 n) {
    if (n == 0) {
        return TRUE;
    }
    if (b->len < n) {
        return FALSE;
    }
    memcpy(dst, b->data + b->pos, n);
    b->pos += n;
    return TRUE;
}

#pragma thumb reset
