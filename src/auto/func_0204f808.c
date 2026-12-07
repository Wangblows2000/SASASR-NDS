/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042fb8();
s32 func_02042ec8();
s32 func_0206c650();

s32 func_0204f808(s32 p0, s32 p1) {
    s32 t0 = func_02042fb8(*(u32 *)data_027e018c);
    s32 v1 = t0;
    if (t0 == 3) {
        s32 t2 = func_02042ec8(*(u32 *)data_027e018c);
        s32 t3 = func_0206c650(((u8 *)p1 + 0x14), *(u8 *)((u8 *)t2 + 0x31b6));
        v1 = t3;
    }
    return v1;
}

#pragma thumb reset
