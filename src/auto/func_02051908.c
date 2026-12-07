/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042fcc();
s32 func_02043014();

void func_02051908(void) {
    func_02042fcc(*(u32 *)data_027e018c);
    func_02043014(*(u32 *)data_027e018c, 1);
}

#pragma thumb reset
