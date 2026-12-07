/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209c69c();

void func_020a8578(u8 *p0) {
    func_0209c69c(*(u32 *)p0);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    *(u32 *)p0 = 0;
    func_0209c69c(t0);
    *(u32 *)((u8 *)p0 + 0x4) = 0;
}

#pragma thumb reset
