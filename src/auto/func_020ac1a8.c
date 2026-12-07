/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121040[];
extern u8 data_02121048[];

s32 func_020ac1a8(s32 p0, s32 p1) {
    *(u32 *)((u8 *)data_02121040 + 0x8) = p0;
    *(u32 *)((u8 *)data_02121040 + 0xc) = p1;
    return (s32)data_02121048;
}

#pragma thumb reset
