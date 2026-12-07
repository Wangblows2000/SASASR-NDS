/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02123fbc[];
s32 func_020d5174();

void func_020becb0(void) {
    func_020d5174(data_02123fbc, 0, 0x170);
}

#pragma thumb reset
