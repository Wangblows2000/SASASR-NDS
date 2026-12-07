/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212036c[];

s32 func_020896ac(void) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)data_0212036c + 0x4) + 0x14) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
