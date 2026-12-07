/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209ae5c();

void func_020b3748(u8 *p0) {
    func_0209ae5c(*(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset
