/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b7288();
s32 func_020d7118();
s32 func_020d72a0();
void func_020b70b0();
s32 func_020d6b04();
s32 func_020d6da8();

s32 func_020b7390(s32 p0, s32 p1, u8 *p2) {
    s32 t0 = func_020b7288(p2);
    func_020d7118(p1, p0, *(u8 *)((u8 *)p2 + 0x3));
    func_020d72a0(((u8 *)p1 + 0xe0));
    func_020d6b04(((u8 *)p1 + 0x20), (u32)func_020b70b0, p1, ((s32)p0 + t0), *(u16 *)p2, *(u8 *)((u8 *)p2 + 0x2));
    func_020d6da8(((u8 *)p1 + 0x20));
    return ((s32)p0 + t0);
}

#pragma thumb reset
