/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021205fc[];

s32 func_020996c0(void) {
    return *(u32 *)((u8 *)data_021205fc + 0x4);
}

#pragma thumb reset
