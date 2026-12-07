/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038338();
s32 func_020699b0();

s32 func_020699d4(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x14) = p2;
    s32 t0 = func_02038338(((s32)p1 << 3));
    *(u32 *)((u8 *)p0 + 0x8) = t0;
    s32 t1 = func_02038338((*(u32 *)p0 * 0xe), *(u32 *)p0);
    *(u32 *)((u8 *)p0 + 0xc) = t1;
    func_020699b0(((u8 *)p0 + 0x18), 0, 0);
    return (s32)p0;
}

#pragma thumb reset
