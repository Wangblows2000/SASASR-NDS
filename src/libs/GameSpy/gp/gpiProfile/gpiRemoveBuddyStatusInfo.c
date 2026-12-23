/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gsifree();
s32 ArrayFree();

void gpiRemoveBuddyStatusInfo(u8 *p0) {
    gsifree(*(u32 *)((u8 *)p0 + 0x8));
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    gsifree(t0);
    s32 t1 = *(u32 *)((u8 *)p0 + 0x10);
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    gsifree(t1);
    s32 t2 = *(u32 *)((u8 *)p0 + 0x14);
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    gsifree(t2);
    s32 t3 = *(u32 *)((u8 *)p0 + 0x38);
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    ArrayFree(t3);
    *(u32 *)((u8 *)p0 + 0x38) = 0;
    gsifree(p0);
}

#pragma thumb reset
