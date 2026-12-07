/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02124148[];
s32 func_020c0b30();

void func_020c0d3c(s32 p0, s32 p1, s32 p2) {
    if ((s32)p0 != 0) {
        func_020c0b30(*(u32 *)data_02124148, p0, p2, p0);
    }
    if (*(u32 *)((u8 *)data_02124148 + 0x10) != 0) {
        if ((s32)p1 != 0) {
            func_020c0b30(*(u32 *)((u8 *)data_02124148 + 0x4), p1, p2);
        }
    }
}

#pragma thumb reset
