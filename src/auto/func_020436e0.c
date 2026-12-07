/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02043668();
s32 func_020c0710();

s32 func_020436e0(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    s32 t0 = func_02043668(p1, p2, 0x49);
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    s32 t1 = func_020c0710(t0, p2, 0);
    *(u32 *)((u8 *)p0 + 0x8) = t1;
    return (s32)p0;
}

#pragma thumb reset
