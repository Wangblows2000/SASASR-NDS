/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNSi_GfdAddNewFreeBlock(u8 *p0, u8 *p1, s32 p2, s32 p3) {
    s32 t0 = *(u32 *)p1;
    if (t0 != 0) {
        *(u32 *)p1 = *(u32 *)((u8 *)t0 + 0xc);
    }
    if (t0 != 0) {
        *(u32 *)t0 = p2;
        *(u32 *)((u8 *)t0 + 0x4) = p3;
        *(u32 *)((u8 *)t0 + 0x8) = 0;
        *(u32 *)((u8 *)t0 + 0xc) = 0;
        s32 t1 = *(u32 *)p0;
        if (t1 != 0) {
            *(u32 *)((u8 *)t1 + 0x8) = t0;
        }
        *(u32 *)((u8 *)t0 + 0xc) = *(u32 *)p0;
        *(u32 *)((u8 *)t0 + 0x8) = 0;
        *(u32 *)p0 = t0;
        return 1;
    }
    return 0;
}

#pragma thumb reset
