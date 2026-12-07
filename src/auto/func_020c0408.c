/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c0408(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)((u8 *)p1 + 0x8) = p2;
    s32 v0;
    if ((s32)p2 != 0) {
        s32 t1 = *(u32 *)((u8 *)p2 + 0xc);
        *(u32 *)((u8 *)p2 + 0xc) = (u32)p1;
        v0 = t1;
    } else {
        s32 t2 = *(u32 *)p0;
        *(u32 *)p0 = (u32)p1;
        v0 = t2;
    }
    *(u32 *)((u8 *)p1 + 0xc) = v0;
    if (v0 != 0) {
        *(u32 *)((u8 *)v0 + 0x8) = (u32)p1;
    } else {
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
    }
    return (s32)p1;
}

#pragma thumb reset
