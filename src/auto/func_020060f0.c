/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021145d0[];

s32 func_020060f0(s32 p0) {
    if (*(u8 *)((u8 *)data_021145d0 + 0x1) != 0) {
        return 1;
    }
    return *(u8 *)((u8 *)p0 + 0x20f);
}

#pragma thumb reset
