/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042fb8();
s32 func_02042fb4();
s32 func_0204563c();

void func_0204f614(void) {
    s32 t0 = func_02042fb8(*(u32 *)data_027e018c);
    if (t0 == 2) {
        func_02042fb4(*(u32 *)data_027e018c);
        func_0204563c();
    }
}

#pragma thumb reset
