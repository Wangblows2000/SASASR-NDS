#include <nitro/types.h>

#pragma thumb on

extern void func_020cea18(void *p, s32 a, s32 n);

void func_02039010(void *self, void *p, u32 color, s32 unused, s32 n) {
    if (n < 0) n = 0;
    if (n > 10) n = 10;
    func_020cea18(p, 0, n);
    *(vu32 *)0x04000358 = color | 0x1f0000;
}

#pragma thumb reset
