#include <nitro/types.h>
#include <w24/buf.h>

#pragma thumb on

extern char data_0210c440[];
extern char data_0210c444[];
s32 func_020e378c(const char *s);
s32 func_020754c8(u64 v, char *out, s32 n);
BOOL func_02072920(u8 *o, W24Buf *b, s32 n);
s32 func_020d683c(char *buf, u32 n, const char *fmt, ...);

BOOL func_020727a4(u8 *o, const char *name, u64 v) {
    s32 vl;
    s32 n;
    s32 avail;
    char *p;
    W24Buf *b = (W24Buf *)(o + 0x1a34);
    const char *fmt = data_0210c440;
    if (*(u32 *)(o + 0x1a30) != 0) {
        fmt = data_0210c444;
    }
    (*(u32 *)(o + 0x1a30))++;
    vl = func_020754c8(v, NULL, 0);
    n = vl + (func_020e378c(fmt) - 2 + func_020e378c(name));
    avail = b->end - b->cur;
    if (n > avail) {
        if (!func_02072920(o, b, n - avail + 1)) {
            return TRUE;
        }
        avail = b->end - b->cur;
    }
    b->cur += func_020d683c(b->cur, avail, fmt, name);
    if (func_020754c8(v, b->cur, b->end - b->cur - 1) < 0) {
        return TRUE;
    }
    p = b->cur;
    b->cur = p + vl;
    p[vl] = 0;
    return FALSE;
}

#pragma thumb reset
