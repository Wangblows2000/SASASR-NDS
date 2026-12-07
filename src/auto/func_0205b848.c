/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210a0c0[];
s32 func_0205952c();
s32 func_02038344();

s32 func_0205b848(u8 *p0) {
    *(u32 *)p0 = (u32)data_0210a0c0;
    if ((u32)(*(u32 *)((u8 *)p0 + 0x7c) - 0x1) <= (u32)1) {
        ((s32 (*)())*(u32 *)(*(u32 *)*(u32 *)((u8 *)p0 + 0x68) + 0xb4))(*(u32 *)((u8 *)p0 + 0x68), p0);
    }
    func_0205952c(p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
