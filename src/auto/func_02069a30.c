/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210b120[];
s32 func_02069b64();

s32 func_02069a30(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = (u32)data_0210b120;
    s32 t0 = func_02069b64(p0, p2);
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    *(u8 *)((u8 *)p0 + 0x8) = 1;
    *(u32 *)((u8 *)p0 + 0xc) = p1;
    return (s32)p0;
}

#pragma thumb reset
