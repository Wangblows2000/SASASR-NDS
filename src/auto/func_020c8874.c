/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c88e8();
extern u8 data_021288d0[];
s32 func_020c894c();
extern u8 data_02126e34[];
s32 func_020c85a4();

void func_020c8874(s32 p0) {
    s32 t0 = ((s32)(*(u32 *)((u8 *)p0 + 0x118) << 0x1f) >> 0x1f);
    if (t0 != 0) {
        func_020c88e8(p0, t0);
        ((s32 (*)())*(u32 *)((u8 *)p0 + 0x170))(p0, *(u32 *)((u8 *)p0 + 0x170));
        func_020c894c(data_021288d0, p0);
        s32 t1 = *(u32 *)((u8 *)data_02126e34 + 0x4);
        if (t1 != 0) {
            func_020c894c((t1 + 0x10e0), p0);
        }
        func_020c85a4(p0);
    }
}

#pragma thumb reset
