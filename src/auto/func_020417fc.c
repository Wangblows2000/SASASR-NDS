/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5208();

void func_020417fc(s32 p0, s32 p1) {
    func_020d5208(p1, ((u8 *)p0 + 0x3fc), 0xc);
}

#pragma thumb reset
