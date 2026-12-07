/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e7ca4();
s32 func_020e87c8();

void func_02063bc8(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())*(u32 *)(*(u32 *)t0 + 0x90))(t0, *(u32 *)(*(u32 *)t0 + 0x90));
        s32 t2 = func_020e7ca4(*(u32 *)((u8 *)p0 + 0x54));
        func_020e87c8(t2, t1);
        return;
    }
    func_020e7ca4(*(u32 *)((u8 *)p0 + 0x54));
}

#pragma thumb reset
