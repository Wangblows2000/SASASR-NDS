/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_Http_AllocBuffer(s32 p0, u8 *p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x1010);
    if ((s32)p2 == 0) {
        return 0;
    }
    s32 t1 = ((s32 (*)())t0)(0, p2, t0);
    *(u32 *)p1 = t1;
    if (t1 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)p1 + 0x4) = t1;
    *(u32 *)((u8 *)p1 + 0x8) = (t1 + (s32)p2);
    *(u32 *)((u8 *)p1 + 0xc) = p2;
    return 1;
}

#pragma thumb reset
