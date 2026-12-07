/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042fb8();
s32 func_02042ec8();
s32 func_0206c650();

s32 func_0204f714(s32 p0, s32 p1) {
    u32 t0 = *(u32 *)data_027e018c;
    s32 t1 = func_02042fb8(t0);
    s32 v2 = t1;
    if (t1 == 3) {
        u32 t3 = *(u32 *)data_027e018c;
        s32 t4 = func_02042ec8(t3);
        u32 t5 = *(u32 *)((u8 *)t4 + 0x31a8);
        s32 t6 = func_0206c650(((u8 *)p1 + 0x14), t5);
        v2 = t6;
    }
    return v2;
}

#pragma thumb reset
