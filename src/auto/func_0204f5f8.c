/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041810();
s32 func_02043124();

void func_0204f5f8(void) {
    func_02043154(*(u32 *)data_027e018c);
    func_02041810();
    func_02043124(*(u32 *)data_027e018c);
}

#pragma thumb reset
