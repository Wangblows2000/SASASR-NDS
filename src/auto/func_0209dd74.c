/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209ae30();

void func_0209dd74(u8 *p0) {
    func_0209ae30(*(u32 *)((u8 *)p0 + 0x20));
}

#pragma thumb reset
