/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020a6fd0();
s32 func_020a85c4();
s32 func_0209b150();
s32 func_0209c69c();

void func_020a3a00(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    func_020a6fd0(p0, 1);
    func_020a85c4(p0);
    func_0209b150(*(u32 *)((u8 *)t0 + 0x5c8));
    func_0209c69c(t0);
    *(u32 *)p0 = 0;
}

#pragma thumb reset
