/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121c3c[];
s32 func_020d5174();

void func_020b8788(void) {
    func_020d5174(data_02121c3c, 0, 8);
}

#pragma thumb reset
