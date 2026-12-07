/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b3f1c();
s32 func_020b23c4();
s32 func_0209c69c();

void func_020b3094(s32 p0) {
    func_020b3f1c(((u8 *)p0 + 0x4c));
    func_020b23c4(p0);
    func_0209c69c(p0);
}

#pragma thumb reset
