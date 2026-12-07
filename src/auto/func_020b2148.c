/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020b2148(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p1 + 0x24) = *(u32 *)p0;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    *(u32 *)p0 = (u32)p1;
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
    }
    *(u32 *)((u8 *)p0 + 0x8) = (*(u32 *)((u8 *)p0 + 0x8) + 0x1);
}

#pragma thumb reset
