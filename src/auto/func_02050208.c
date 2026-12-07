/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02042d00();

void func_02050208(void) {
    func_02042d00(*(u32 *)data_027e018c);
}

#pragma thumb reset
