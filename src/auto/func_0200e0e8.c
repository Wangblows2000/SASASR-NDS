/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203d2ec();
s32 func_0200d7b8();

void func_0200e0e8(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x9c) == 5) {
        func_0203d2ec(*(u32 *)((u8 *)p0 + 0xb0));
    }
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)p0 + 0x9c);
        if (t1 >= 2) {
            func_0200d7b8(t0, t1);
        }
    }
}

#pragma thumb reset
