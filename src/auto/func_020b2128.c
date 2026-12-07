/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020b2128(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x24) = p1;
    }
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)((u8 *)p1 + 0x24) = 0;
    if (*(u32 *)p0 == 0) {
        *(u32 *)p0 = (u32)p1;
    }
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
}

#pragma thumb reset
