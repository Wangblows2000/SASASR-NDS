/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02117614[];

s32 func_0203fee0(s32 p0) {
    if ((7 & *(u32 *)((u8 *)data_02117614 + 0xc)) != 0) {
        if ((u32)(*(u32 *)0x2fffc3c - *(u32 *)((u8 *)data_02117614 + 0x8)) < (u32)(s32)p0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
