/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120404[];

void func_0208e418(s32 p0, s32 p1) {
    *(u8 *)((*(u32 *)data_02120404 + ((s32)p0 << 6)) + 0x38) = p1;
}

#pragma thumb reset
