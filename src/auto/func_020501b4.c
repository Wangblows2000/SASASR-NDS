/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041f94();
s32 func_0206c68c();
s32 func_0206c650();

void func_020501b4(s32 p0, s32 p1) {
    s32 t0 = func_02043154(*(u32 *)data_027e018c);
    if (t0 != 0) {
        func_02043154(*(u32 *)data_027e018c);
        s32 t1 = func_02041f94();
        func_0206c68c(((u8 *)p1 + 0x14), t1);
        return;
    }
    func_0206c650(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
