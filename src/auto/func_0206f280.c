/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211bf5c[];

s32 func_0206f280(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)data_0211bf5c + 0xc) + 0xc);
}

#pragma thumb reset
