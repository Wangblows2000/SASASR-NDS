/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042ed0();
s32 func_0204097c();

void func_020517a4(void) {
    s32 t0 = func_02042ed0(*(u32 *)data_027e018c);
    if (t0 != 0) {
        s32 t1 = func_02042ed0(*(u32 *)data_027e018c);
        func_0204097c(t1, 1);
    }
}

#pragma thumb reset
