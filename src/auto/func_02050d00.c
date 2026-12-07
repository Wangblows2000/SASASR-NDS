/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042fb8();
s32 func_02042ec8();
s32 func_020442ec();
s32 func_0206c650();

void func_02050d00(s32 p0, u8 *p1) {
    s32 t0 = func_02042fb8(*(u32 *)data_027e018c);
    if (t0 == 3) {
        s32 t1 = func_02042ec8(*(u32 *)data_027e018c);
        if (t1 != 0) {
            s32 t2 = func_02042ec8(*(u32 *)data_027e018c);
            s32 t3 = func_020442ec(t2, *(u32 *)*(u32 *)((u8 *)p1 + 0xc), 0);
            func_0206c650(((u8 *)p1 + 0x14), t3);
            return;
        }
    }
    func_0206c650(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
