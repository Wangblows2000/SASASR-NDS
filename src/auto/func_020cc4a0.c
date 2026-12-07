/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020cc488();
extern u8 data_0212947c[];
s32 func_020ca314();

s32 func_020cc4a0(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020ca314(*(u32 *)data_0212947c, p2, p1, p3, (u32)func_020cc488, p0, 1);
    return 0x100;
}

#pragma thumb reset
