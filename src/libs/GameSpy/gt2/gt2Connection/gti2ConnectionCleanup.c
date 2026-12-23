/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();
s32 ArrayFree();

void gti2ConnectionCleanup(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x38);
    if (t0 != 0) {
        gsifree(t0);
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x44);
    if (t1 != 0) {
        gsifree(t1);
    }
    s32 t2 = *(u32 *)((u8 *)p0 + 0x50);
    if (t2 != 0) {
        gsifree(t2);
    }
    s32 t3 = *(u32 *)((u8 *)p0 + 0x5c);
    if (t3 != 0) {
        ArrayFree(t3);
    }
    s32 t4 = *(u32 *)((u8 *)p0 + 0x60);
    if (t4 != 0) {
        ArrayFree(t4);
    }
    s32 t5 = *(u32 *)((u8 *)p0 + 0x98);
    if (t5 != 0) {
        ArrayFree(t5);
    }
    s32 t6 = *(u32 *)((u8 *)p0 + 0x9c);
    if (t6 != 0) {
        ArrayFree(t6);
    }
    gsifree(p0);
}

#pragma thumb reset
