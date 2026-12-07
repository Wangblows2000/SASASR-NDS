/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e1324();

void func_0209dd8c(s32 p0, s32 p1) {
    func_020e1324(((u8 *)p0 + 0x10), ((u8 *)p1 + 0x10), 0x10);
}

#pragma thumb reset
