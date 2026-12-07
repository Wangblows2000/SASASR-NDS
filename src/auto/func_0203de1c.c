/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c11ac();
s32 func_020c1f34();
s32 func_020c1ee8();
s32 func_020c1f20();

void func_0203de1c(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = func_020c11ac(*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x44) + 0x4), ((u32)((s32)p1 << 0x10) >> 0x10));
    if (t0 != 0) {
        s32 t1 = (*(u32 *)((u8 *)p0 + 0x44) + 0x8);
        *(u32 *)((u8 *)p0 + 0x30) = p1;
        func_020c1f34(t1, p2);
        func_020c1ee8((*(u32 *)((u8 *)p0 + 0x44) + 0x8), t0);
        func_020c1f20((*(u32 *)((u8 *)p0 + 0x44) + 0x8));
    }
}

#pragma thumb reset
