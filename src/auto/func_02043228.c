/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_020436c4();

void func_02043228(void) {
    func_020436c4(*(u32 *)*(u32 *)data_027e018c);
}

#pragma thumb reset
