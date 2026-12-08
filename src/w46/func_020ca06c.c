#include <nitro/types.h>

#pragma thumb on

void func_020c9ef0(u32 hi, u32 lo);

void func_020ca06c(void) {
    func_020c9ef0(0xb5, 0);
    *(vu32 *)0x040001a4 = ((*(u32 *)0x02fffae0 & ~0x07000000) | 0xa0000000) & ~0x1fff;
    while (*(vu32 *)0x040001a4 & 0x80000000) {
    }
}

#pragma thumb reset
