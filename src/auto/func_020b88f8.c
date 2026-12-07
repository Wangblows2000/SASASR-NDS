/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121c44[];
s32 func_020b8908();

void func_020b88f8(s32 p0) {
    func_020b8908(data_02121c44, p0);
}

#pragma thumb reset
