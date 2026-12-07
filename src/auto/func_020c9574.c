/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021288dc[];

void func_020c9574(s32 p0) {
    *(u32 *)data_021288dc = p0;
}

#pragma thumb reset
