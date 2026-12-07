/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212027c[];

s32 func_0207cf08(void) {
    return *(u8 *)((u8 *)*(u32 *)data_0212027c + 0x11c);
}

#pragma thumb reset
