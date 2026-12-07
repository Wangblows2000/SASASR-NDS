/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02067b98();
extern u8 data_02118c6c[];
s32 func_020675b8();

s32 func_02066ad8(s32 p0, s32 p1) {
    s32 t0 = func_02067b98(*(u32 *)((u8 *)p0 + 0xdc));
    if (t0 != 0) {
        *(u32 *)*(u32 *)((u8 *)p0 + 0x11c) = p1;
        s32 t1 = func_020675b8(data_02118c6c, *(u32 *)*(u32 *)((u8 *)p0 + 0x11c));
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x14) = t1;
        *(u8 *)((u8 *)p0 + 0xce) = (0x10 | *(u8 *)((u8 *)p0 + 0xce));
        return 1;
    }
    return 0;
}

#pragma thumb reset
