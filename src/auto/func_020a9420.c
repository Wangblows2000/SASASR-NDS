/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209c69c();
s32 func_0209ae30();

void func_020a9420(s32 p0, u8 *p1) {
    func_0209c69c(*(u32 *)((u8 *)p1 + 0x1c));
    s32 t0 = *(u32 *)((u8 *)p1 + 0x2c);
    *(u32 *)((u8 *)p1 + 0x1c) = 0;
    func_0209c69c(t0);
    s32 t1 = *(u32 *)((u8 *)p1 + 0x3c);
    *(u32 *)((u8 *)p1 + 0x2c) = 0;
    if (t1 != 0) {
        func_0209ae30(t1);
        *(u32 *)((u8 *)p1 + 0x3c) = 0;
    }
    func_0209c69c(p1);
}

#pragma thumb reset
