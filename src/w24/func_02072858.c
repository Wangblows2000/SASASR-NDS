#include <nitro/types.h>
#include <w24/buf.h>

#pragma thumb on

extern char data_0210c44c[];
s32 func_020e378c(const char *s);
BOOL func_02072920(u8 *o, W24Buf *b, s32 n);
s32 func_020d683c(char *buf, u32 n, const char *fmt, ...);

BOOL func_02072858(u8 *o, const char *s) {
    s32 n;
    s32 avail;
    s32 r;
    W24Buf *b = (W24Buf *)(o + 0x1a34);
    n = func_020e378c(s);
    avail = b->end - b->cur;
    if (n > avail) {
        if (!func_02072920(o, b, n - avail + 1)) {
            return TRUE;
        }
        avail = b->end - b->cur;
    }
    r = func_020d683c(b->cur, avail, data_0210c44c, s);
    if (r != n) {
        return TRUE;
    }
    b->cur += r;
    return FALSE;
}

#pragma thumb reset
