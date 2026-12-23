/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();
s32 ArrayFree();

void gpiDestroyPeer(s32 p0, u8 *p1) {
    gsifree(*(u32 *)((u8 *)p1 + 0x1c));
    s32 t0 = *(u32 *)((u8 *)p1 + 0x2c);
    *(u32 *)((u8 *)p1 + 0x1c) = 0;
    gsifree(t0);
    s32 t1 = *(u32 *)((u8 *)p1 + 0x3c);
    *(u32 *)((u8 *)p1 + 0x2c) = 0;
    if (t1 != 0) {
        ArrayFree(t1);
        *(u32 *)((u8 *)p1 + 0x3c) = 0;
    }
    gsifree(p1);
}

#pragma thumb reset
