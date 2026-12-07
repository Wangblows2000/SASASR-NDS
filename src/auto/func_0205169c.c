/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042ed0();
s32 func_02040dfc();
extern u8 data_02114d7c[];
s32 func_020208a0();

void func_0205169c(void) {
    s32 t0 = func_02042ed0(*(u32 *)data_027e018c);
    if (t0 != 0) {
        s32 t1 = func_02042ed0(*(u32 *)data_027e018c);
        s32 t2 = func_02040dfc(t1, 1);
        if (t2 != 0) {
            func_020208a0(*(u32 *)data_02114d7c, (t2 + 0x2));
        }
    }
}

#pragma thumb reset
