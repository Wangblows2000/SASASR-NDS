/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0200eea4();
extern u8 data_02106f0c[];
s32 func_020ea474();

s32 func_02032424(u8 *p0) {
    func_0200eea4();
    *(u32 *)p0 = (u32)data_02106f0c;
    *(u32 *)((u8 *)p0 + 0x160) = 0;
    *(u32 *)((u8 *)p0 + 0x164) = 0x10;
    s32 t0 = func_020ea474(*(u32 *)((u8 *)p0 + 0x164), 0x10, 0, 0, 0);
    *(u32 *)((u8 *)p0 + 0x168) = t0;
    *(u32 *)((u8 *)p0 + 0x18c) = 0xf;
    *(u32 *)((u8 *)p0 + 0x190) = 0;
    return (s32)p0;
}

#pragma thumb reset
