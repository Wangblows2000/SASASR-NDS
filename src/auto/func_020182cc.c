/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02104714[];
s32 func_0200d284();
s32 func_0200ef00();
s32 func_02038344();

s32 func_020182cc(u8 *p0) {
    *(u32 *)p0 = (u32)data_02104714;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    func_0200d284(((u8 *)p0 + 0x50));
    func_0200ef00(p0);
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
