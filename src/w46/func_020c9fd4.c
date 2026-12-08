#include <nitro/types.h>

#pragma thumb on

void func_020c9ef0(u32 hi, u32 lo);

u32 func_020c9fd4(void) {
    if (!(*(u32 *)0x02fffc00 & 0x20000000)) {
        return 0x20;
    }
    func_020c9ef0(0xd6, 0);
    *(vu32 *)0x040001a4 = ((*(u32 *)0x02fffae0 & ~0x07000000) | 0xa7000000) & ~0x1fff;
    while (!(*(vu32 *)0x040001a4 & 0x00800000)) {
    }
    return *(vu32 *)0x04100010;
}

#pragma thumb reset
