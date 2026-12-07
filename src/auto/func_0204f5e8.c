/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042fcc();

void func_0204f5e8(void) {
    func_02042fcc(*(u32 *)data_027e018c);
}

#pragma thumb reset
