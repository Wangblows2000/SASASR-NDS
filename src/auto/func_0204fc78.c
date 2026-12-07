/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
void func_0204f888();
s32 func_020430ec();

void func_0204fc78(void) {
    func_020430ec(*(u32 *)data_027e018c, 0, (u32)func_0204f888);
}

#pragma thumb reset
