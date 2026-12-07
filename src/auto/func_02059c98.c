/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02057bec();

void func_02059c98(s32 p0) {
    func_02057bec();
    *(u32 *)((u8 *)p0 + 0x168) = 0;
}

#pragma thumb reset
