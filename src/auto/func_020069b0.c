/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114f5d[];
s32 func_020380d0();
s32 func_020d7dd8();

s32 func_020069b0(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x338) != 0) {
        if (*(u8 *)((u8 *)p0 + 0x20d) != 0) {
            return 1;
        }
        *(u32 *)((u8 *)p0 + 0x338) = 0;
        *(u8 *)data_02114f5d = 1;
        func_020380d0(3, *(u32 *)((u8 *)p0 + 0x340));
        *(u8 *)data_02114f5d = 0;
        *(u32 *)((u8 *)p0 + 0x340) = 0;
        func_020d7dd8();
    }
    return 0;
}

#pragma thumb reset
