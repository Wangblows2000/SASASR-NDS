/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042ec8();
s32 func_02043aec();

void func_02051920(void) {
    s32 t0 = *(u32 *)data_027e018c;
    if (t0 != 0) {
        s32 t1 = func_02042ec8(t0);
        if (t1 != 0) {
            func_02042ec8(*(u32 *)data_027e018c);
            func_02043aec();
        }
    }
}

#pragma thumb reset
