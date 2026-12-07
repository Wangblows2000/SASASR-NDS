/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209ae30();
s32 func_0209c69c();

void func_020a0f20(u8 *p0) {
    func_0209ae30(*(u32 *)p0);
    func_0209c69c(p0);
}

#pragma thumb reset
