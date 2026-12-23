/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void SpringVec_ctor(u8 *p0, u8 *p1, u8 *p2) {
    *(u32 *)p0 = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p1 + 0x8);
    *(u32 *)((u8 *)p0 + 0xc) = *(u32 *)p2;
    *(u32 *)((u8 *)p0 + 0x10) = *(u32 *)((u8 *)p2 + 0x4);
    *(u32 *)((u8 *)p0 + 0x14) = *(u32 *)((u8 *)p2 + 0x8);
}

#pragma thumb reset
