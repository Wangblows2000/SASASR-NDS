/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042fb8();
s32 func_02043154();
s32 func_02041810();
s32 func_02042f38();
s32 func_0206c650();

void func_0204f46c(s32 p0, s32 p1) {
    s32 t0 = func_02042fb8(*(u32 *)data_027e018c);
    if (t0 == 0) {
        func_02043154(*(u32 *)data_027e018c);
        func_02041810();
        s32 t1 = func_02042f38(*(u32 *)data_027e018c);
        if (t1 != 0) {
            func_0206c650(((u8 *)p1 + 0x14), 1);
            return;
        }
    }
    func_0206c650(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset
