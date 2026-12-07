/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210360c[];
s32 func_0200a698();
s32 func_02038344();

s32 func_0200a548(u8 *p0) {
    *(u32 *)p0 = (u32)data_0210360c;
    func_0200a698(p0, ((u8 *)p0 + 0x4c), 6);
    func_0200a698(p0, ((u8 *)p0 + 0x8), 0xb);
    func_0200a698(p0, ((u8 *)p0 + 0x34), 6);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
