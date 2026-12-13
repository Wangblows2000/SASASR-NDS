#include <nitro/types.h>

#pragma thumb on

char *func_020e3954(const char *, s32);
u32 func_020e378c(const char *);
s32 func_020e392c(const char *, const char *, u32);
void func_020e3818(char *, const char *, u32);

s32 func_0208f5b0(const char *key, char *out, const char *src, s32 ch) {
    char *p;
    char *q;
    s32 len;
    p = func_020e3954(src, ch);
    if (p == 0) {
        return -1;
    }
    for (;;) {
        if (func_020e392c(p + 1, key, func_020e378c(key)) == 0 && ((char *)func_020e378c(key))[(u32)p + 1] == ch) {
            break;
        }
        q = func_020e3954(p + 1, ch);
        if (q == 0) {
            return -1;
        }
        p = func_020e3954(q + 1, ch);
        if (p == 0) {
            return -1;
        }
    }
    p = func_020e3954(p + 1, ch);
    if (p == 0) {
        return -1;
    }
    q = func_020e3954(p + 1, ch);
    if (q != 0) {
        len = q - (p + 1);
    } else {
        len = func_020e378c(p + 1);
    }
    if (out == 0) {
        return len;
    }
    func_020e3818(out, p + 1, len);
    out[len] = 0;
    return len;
}

#pragma thumb reset
