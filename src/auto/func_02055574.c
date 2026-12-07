/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c650();
s32 func_020e378c();

void func_02055574(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0xc);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4);
    if (t1 < 0) {
        func_0206c650(((u8 *)p1 + 0x14), 0);
        return;
    }
    s32 t2 = *(u32 *)t0;
    s32 t3 = *(u32 *)((u8 *)t0 + 0x8);
    s32 t4 = func_020e378c(*(u32 *)t0);
    if (t1 >= t4) {
        func_0206c650(((u8 *)p1 + 0x14), 0);
        return;
    }
    *(u8 *)((u8 *)t2 + t1) = *(s8 *)((u8 *)t3 + 0);
}

#pragma thumb reset
