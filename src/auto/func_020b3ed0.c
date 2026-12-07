/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209c69c();
s32 func_0209bd10();
s32 func_020b3e90();
s32 func_020b3e5c();

void func_020b3ed0(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x7c);
    if (t0 != 0) {
        func_0209c69c(t0);
    }
    *(u32 *)((u8 *)p0 + 0x80) = 0;
    *(u32 *)((u8 *)p0 + 0x7c) = 0;
    s32 t1 = *(u32 *)((u8 *)p0 + 0x6b4);
    if (t1 != -1) {
        func_0209bd10(t1);
    }
    *(u32 *)((u8 *)p0 + 0x6b4) = -1;
    *(u32 *)p0 = 1;
    func_020b3e90(p0);
    *(u32 *)((u8 *)p0 + 0x484) = -1;
    func_020b3e5c(p0);
}

#pragma thumb reset
