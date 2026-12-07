/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210903c[];
s32 func_0206c9c0();
s32 func_0206c6e0();
extern u8 data_0210afd8[];
s32 func_0206c61c();

void func_0205515c(s32 p0, s32 p1) {
    if ((s32)data_0210903c != 0) {
        s32 t0 = func_0206c9c0(data_0210903c);
        func_0206c6e0(((u8 *)p1 + 0x14), t0);
        return;
    }
    func_0206c61c(((u8 *)p1 + 0x14), data_0210afd8);
}

#pragma thumb reset
