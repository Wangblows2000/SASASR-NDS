/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042fb8();
s32 func_02042ec8();
s32 func_020434ac();
s32 func_02092548();
s32 func_0206c650();

void func_0204f740(s32 p0, s32 p1) {
    s32 t0 = func_02042fb8();
    if (t0 == 3) {
        s32 t1 = func_02042ec8();
        s32 t2 = func_020434ac(t1);
        if (t2 == 6) {
            s32 t3 = func_02042ec8();
            if (*(u8 *)((u8 *)t3 + 0x31b6) == 0) {
                func_02092548();
                func_0206c650();
                return;
            }
        }
        func_0206c650();
    }
}

#pragma thumb reset
