/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e006c[];

s32 func_0202b890(s32 p0) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)data_027e006c + 0x48) + 0x24) == (s32)p0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
