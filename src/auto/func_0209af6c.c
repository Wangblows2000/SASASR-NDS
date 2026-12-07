/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e2a58();

void func_0209af6c(u8 *p0, s32 p1) {
    func_020e2a58(*(u32 *)((u8 *)p0 + 0x14), *(u32 *)p0, *(u32 *)((u8 *)p0 + 0x8), p1);
}

#pragma thumb reset
