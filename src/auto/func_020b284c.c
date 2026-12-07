/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209b150();
s32 func_0209c69c();

void func_020b284c(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    func_0209b150(*(u32 *)((u8 *)*(u32 *)p0 + 0x18));
    *(u32 *)((u8 *)t0 + 0x18) = 0;
    func_0209c69c(t0);
}

#pragma thumb reset
