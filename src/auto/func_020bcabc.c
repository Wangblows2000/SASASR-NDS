/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129724[];
s32 func_020d6e5c();

void func_020bcabc(s32 p0) {
    if ((u32)(s32)p0 < (u32)0x20) {
        func_020d6e5c(*(u32 *)((u8 *)data_02129724 + 0x4), p0);
    }
}

#pragma thumb reset
