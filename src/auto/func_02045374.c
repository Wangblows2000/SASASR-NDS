/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0204042c();
s32 func_02040484();

void func_02045374(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x31b6) = 1;
    s32 t0 = func_0204042c(*(u32 *)((u8 *)p0 + 0xc), 0xd, 8);
    *(u32 *)((u8 *)t0 + 0xc) = 0xcb20;
    *(u32 *)((u8 *)t0 + 0x10) = 6;
    func_02040484(*(u32 *)((u8 *)p0 + 0xc), t0);
}

#pragma thumb reset
