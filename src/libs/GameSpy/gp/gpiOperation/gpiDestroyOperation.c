/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 shutdown();
s32 closesocket();
s32 gsifree();

void gpiDestroyOperation(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p0;
    if (*(u32 *)p1 == 3) {
        s32 t1 = *(u32 *)((u8 *)p1 + 0x4);
        *(u32 *)((u8 *)t0 + 0x238) = (*(u32 *)((u8 *)t0 + 0x238) - 0x1);
        shutdown(*(u32 *)((u8 *)t1 + 0x4), 2, t0);
        closesocket(*(u32 *)((u8 *)t1 + 0x4));
        gsifree(*(u32 *)((u8 *)t1 + 0x18));
        *(u32 *)((u8 *)t1 + 0x18) = 0;
        gsifree(*(u32 *)((u8 *)t1 + 0x8));
        *(u32 *)((u8 *)t1 + 0x8) = 0;
    }
    gsifree(*(u32 *)((u8 *)p1 + 0x4));
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    gsifree(p1);
}

#pragma thumb reset
