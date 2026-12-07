/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d9034();
s32 func_020d90a4();
s32 func_020c6ac0();
s32 func_020d95f0();

void func_020c6a0c(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    func_020d9034(*(u8 *)((u8 *)p0 + 0x3c));
    s32 t1 = *(u32 *)((u8 *)t0 + 0x1c);
    if (t1 != 0) {
        func_020d90a4(*(u8 *)((u8 *)p0 + 0x3c), 0xffff, t1);
    }
    func_020c6ac0(p0);
    s32 t2 = func_020d95f0();
    *(u32 *)((u8 *)p0 + 0x30) = t2;
    *(u8 *)((u8 *)p0 + 0x2f) = 1;
    *(u8 *)((u8 *)p0 + 0x2c) = 1;
}

#pragma thumb reset
