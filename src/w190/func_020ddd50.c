#include <nitro/types.h>

u8 *func_020c9594(void);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020d5174(void *dst, s32 v, u32 n);
void func_020cb444(void *f, u32 off, u32 whence);
void func_020cb45c(void *f, void *dst, u32 n);

#pragma thumb on

u32 func_020ddd50(u8 *p, void *dst, u32 off, u32 n) {
    if (off < 8) {
        u8 *b = func_020c9594();
        u32 max = 0x160 - off;
        if (n > max) {
            n = max;
        }
        func_020d5208(b + off, dst, n);
    } else {
        if (off < 0x8000) {
            u32 lim = 0x8000 - off;
            u32 k = n;
            if (n > lim) {
                k = lim;
            }
            func_020d5174(dst, 0, n);
            off += k;
            n -= k;
        }
        if (n != 0) {
            func_020cb444(p + 0x10, off, 0);
            func_020cb45c(p + 0x10, dst, n);
        }
    }
    return n;
}

#pragma thumb reset
