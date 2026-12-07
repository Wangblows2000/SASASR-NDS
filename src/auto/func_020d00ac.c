/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129524[];

s32 func_020d00ac(void) {
    return *(u16 *)((u8 *)data_02129524 + 0xe);
}

#pragma thumb reset
