/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02021518();
s32 func_0202156c();
extern u8 data_02114cec[];
s32 func_02018658();

void func_020216d4(s32 p0) {
    func_02021518();
    func_0202156c(p0);
    func_02018658(*(u32 *)data_02114cec, 1);
}

#pragma thumb reset
