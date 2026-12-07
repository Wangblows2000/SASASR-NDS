/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];

s32 func_020207e8(s32 p0) {
    if (*(u32 *)((u8 *)p0 + 0x338) == 4) {
        if (*(u32 *)((u8 *)*(u32 *)data_027e0064 + 0xb08) == 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
