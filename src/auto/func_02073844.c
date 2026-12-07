/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0211dc5c[];
s32 func_020d72bc();
s32 func_020d72f8();

void func_02073844(s32 p0) {
    func_020d72bc((*(u32 *)((u8 *)data_0211dc5c + 0x4) + 0x11dc));
    s32 t0 = *(u32 *)((u8 *)data_0211dc5c + 0x4);
    *(u32 *)((u8 *)t0 + 0x1000) = p0;
    func_020d72f8((*(u32 *)((u8 *)data_0211dc5c + 0x4) + 0x11dc), t0);
}

#pragma thumb reset
