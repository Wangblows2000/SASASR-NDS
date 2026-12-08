#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

BOOL func_0209eee8(W34GBuf *b, void *dst, s32 n);
BOOL func_0209f87c(W34GBuf *b, u32 *out, u32 n);

BOOL func_0209f8c4(W34GBuf *b, s32 *out) {
    s32 len;
    char c = 0;
    if (!func_0209eee8(b, &c, 1)) {
        return FALSE;
    }
    if (c != 0x30) {
        return FALSE;
    }
    if (!func_0209eee8(b, &c, 1)) {
        return FALSE;
    }
    if ((c & 0x80) == 0x80) {
        len = 0;
        c ^= (char)0x80;
        if (!func_0209f87c(b, (u32 *)&len, c)) {
            return FALSE;
        }
        if (len > b->len - b->pos) {
            return FALSE;
        }
        *out = len;
        return TRUE;
    }
    if (c > b->len - b->pos) {
        return FALSE;
    }
    *out = c;
    return TRUE;
}

#pragma thumb reset
