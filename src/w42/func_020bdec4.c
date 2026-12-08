#include <nitro/types.h>

void *func_020bb670(u32 *n, void *s);
void func_020bb70c(u32 n, void *s);
void func_020d5208(const void *src, void *dst, u32 n);

#pragma thumb on
s32 func_020bdec4(u8 *dst, s32 len, void *s) {
    u32 n;
    void *p;
    do {
        p = func_020bb670(&n, s);
        if (n == 0)
            return -1;
        if (n > len)
            n = len;
        func_020d5208(p, dst, n);
        func_020bb70c(n, s);
        len -= n;
        dst += n;
    } while (len > 0);
    return 0;
}
#pragma thumb reset
