#include <nitro/types.h>

#pragma thumb on

void *func_020e1294(void *dst, const void *src, u32 n);

void func_0209f840(void *dst, u32 v, u32 n) {
    u32 be = (u8)(v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | ((v << 24) & 0xff000000);
    u8 *p = (u8 *)&be;
    if (n <= 4) {
        func_020e1294(dst, p + (4 - n), n);
    }
}

#pragma thumb reset
