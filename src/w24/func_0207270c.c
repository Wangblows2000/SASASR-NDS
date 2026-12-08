#include <nitro/types.h>
#include <w24/buf.h>

#pragma thumb on

extern char data_0210c434[];
extern char data_0210c38c[];
s32 func_020e378c(const char *s);
char *func_020e3a28(const char *s, const char *sub);
BOOL func_02072920(u8 *o, W24Buf *b, s32 n);
void *func_020e12ac(void *dst, const void *src, u32 n);
s32 func_020d683c(char *buf, u32 n, const char *fmt, ...);

BOOL func_0207270c(u8 *o, const char *key, const char *val) {
    s32 n;
    char *p;
    char c;
    W24Buf *b = (W24Buf *)(o + 0x1a34);
    n = func_020e378c(val) + (func_020e378c(data_0210c434) - 4 + func_020e378c(key));
    if (n + 1 > b->end - b->cur) {
        if (!func_02072920(o, b, n - (b->end - b->cur) + 1)) {
            return TRUE;
        }
    }
    p = func_020e3a28(b->base, data_0210c38c) + 2;
    c = *p;
    func_020e12ac(p + n, p, func_020e378c(p) + 1);
    p[func_020d683c(p, n + 1, data_0210c434, key, val)] = c;
    b->cur += n;
    return FALSE;
}

#pragma thumb reset
