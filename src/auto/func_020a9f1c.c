/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209c69c();
s32 func_0209ae30();

void func_020a9f1c(u8 *p0) {
    func_0209c69c(*(u32 *)((u8 *)p0 + 0x8));
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    func_0209c69c(t0);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x10);
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    func_0209c69c(t1);
    s32 t2 = *(u32 *)((u8 *)p0 + 0x14);
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    func_0209c69c(t2);
    s32 t3 = *(u32 *)((u8 *)p0 + 0x38);
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    func_0209ae30(t3);
    *(u32 *)((u8 *)p0 + 0x38) = 0;
    func_0209c69c(p0);
}

#pragma thumb reset
