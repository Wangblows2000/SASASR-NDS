/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020d82ac();
s32 func_020d6360();
s32 func_020ce308();
s32 func_020d649c();

void func_020d827c(s32 p0) {
    func_020d6360(4, (u32)func_020d82ac);
    s16 t0 = *(s16 *)((u8 *)p0 + 0x10);
    func_020ce308(t0);
    u16 t1 = *(volatile u16 *)0x4000004;
    *(volatile u16 *)0x4000004 = (0x20 | t1);
    func_020d649c(4, t1, 0x4000004);
}

#pragma thumb reset
