/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129700[];
s32 func_020d86f4();

void func_020d653c(s32 p0, s32 p1) {
    if (((u32)((0x7f00 & (s32)p1) << 8) >> 0x10) == 0x10) {
        *(u16 *)data_02129700 = 1;
        return;
    }
    func_020d86f4(((u32)((0x7f00 & (s32)p1) << 8) >> 0x10), p1);
}

#pragma thumb reset
