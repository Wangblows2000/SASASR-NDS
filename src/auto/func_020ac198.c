/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121040[];
extern u8 data_02121044[];

s32 func_020ac198(s32 p0) {
    *(u32 *)((u8 *)data_02121040 + 0x4) = p0;
    return (s32)data_02121044;
}

#pragma thumb reset
