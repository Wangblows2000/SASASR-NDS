/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02129a64[];
s32 func_020d827c();

void func_020d81c8(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)data_02129a64 + 0x10);
    *(u32 *)((u8 *)p0 + 0x14) = t0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)data_02129a64 + 0x10) = (u32)p0;
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x18) = (u32)p0;
        return;
    }
    *(u32 *)((u8 *)data_02129a64 + 0xc) = (u32)p0;
    func_020d827c(p0, data_02129a64, 0, t0);
}

#pragma thumb reset
