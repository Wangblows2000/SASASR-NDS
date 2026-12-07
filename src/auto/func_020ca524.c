/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129240[];

s32 func_020ca524(void) {
    return *(u32 *)((u8 *)data_02129240 + 0x4);
}

#pragma thumb reset
