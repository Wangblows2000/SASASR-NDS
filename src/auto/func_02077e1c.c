/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d5040();
s32 func_020d5208();

void func_02077e1c(u8 *p0, u8 *p1) {
    func_020d5040(0, ((u8 *)p1 + 0xc), 0x20);
    *(u16 *)((u8 *)p1 + 0xa) = *(u32 *)p0;
    func_020d5208(((u8 *)p0 + 0x4), ((u8 *)p1 + 0xc), *(u16 *)((u8 *)p1 + 0xa));
}

#pragma thumb reset
