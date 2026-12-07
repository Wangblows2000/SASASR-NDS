/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212030c[];
extern u8 data_020fdabc[];
s32 func_02084fc8();
s32 func_02085138();

void func_02085228(s32 p0) {
    *(u8 *)data_0212030c = p0;
    s32 t0 = func_02084fc8(*(u8 *)((u8 *)data_020fdabc + (s32)p0), data_020fdabc);
    *(u8 *)((u8 *)data_0212030c + 0x2) = t0;
    func_02085138();
}

#pragma thumb reset
