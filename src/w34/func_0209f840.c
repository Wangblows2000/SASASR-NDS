#include <nitro/types.h>

#pragma thumb on

void *func_020e1294(void *dst, const void *src, u32 n);

void func_0209f840(void *dst, u32 v, u32 n) {
    u32 be = ((v << 24) & 0xff000000) | ((v << 8) & 0xff0000) | (((v >> 8) & 0xff00) | (u8)(v >> 24));
    if (n <= 4) {
        func_020e1294(dst, (u8 *)&be + (4 - n), n);
    }
}

#pragma thumb reset
