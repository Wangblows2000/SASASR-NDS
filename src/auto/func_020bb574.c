/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d6df0();
s32 func_020d83fc();
s32 func_020d8410();
s32 func_020ba61c();
s32 func_020ba5bc();

void func_020bb574(u8 *p0) {
    func_020d6df0();
    s32 t0 = func_020d83fc();
    s32 t1 = *(u8 *)((u8 *)p0 + 0x8);
    if ((u32)((u32)((*(u8 *)((u8 *)p0 + 0x8) + 0xfd) << 0x18) >> 0x18) <= (u32)1) {
        *(u8 *)((u8 *)p0 + 0x8) = 7;
        func_020d8410(t0, 7, t1);
        func_020ba61c(p0);
        return;
    }
    if (t1 != 0) {
        func_020d8410();
        func_020ba5bc(p0, 2);
        return;
    }
    func_020d8410();
}

#pragma thumb reset
