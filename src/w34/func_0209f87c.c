#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

BOOL func_0209eee8(W34GBuf *b, void *dst, s32 n);

BOOL func_0209f87c(W34GBuf *b, u32 *out, u32 n) {
    u32 v;
    if (n > 4) {
        return FALSE;
    }
    if (!func_0209eee8(b, (u8 *)out + (4 - n), n)) {
        return FALSE;
    }
    v = *out;
    *out = (u8)(v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
    return TRUE;
}

#pragma thumb reset
