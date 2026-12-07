/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02103ef4[];
s32 func_02038344();

s32 func_0200eedc(u8 *p0) {
    *(u32 *)p0 = (u32)data_02103ef4;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4c);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    func_02038344(p0);
    return (s32)p0;
}

#pragma thumb reset
