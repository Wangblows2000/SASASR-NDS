/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02016cdc();

void func_020551d8(s32 p0, u8 *p1) {
    func_02016cdc(*(u32 *)*(u32 *)((u8 *)p1 + 0xc), p1);
}

#pragma thumb reset
