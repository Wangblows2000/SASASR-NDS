/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209c69c();

void func_020a9efc(u8 *p0) {
    func_0209c69c(*(u32 *)((u8 *)p0 + 0xc));
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    func_0209c69c(t0);
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    func_0209c69c(p0);
}

#pragma thumb reset
