#include <nitro/types.h>

#pragma thumb on

void func_020798f0(u8 **cur, u8 *end, void *a, void *b);

void func_02079940(u16 *p, void *a, void *b) {
    u8 *cur = (u8 *)p + 8;
    u16 v = *p;
    func_020798f0(&cur, cur + (u16)((u8)(v >> 8) | (0xff00 & (v << 8))), a, b);
}

#pragma thumb reset
