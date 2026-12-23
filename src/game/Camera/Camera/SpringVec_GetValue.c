/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void SpringVec_GetValue(u8 *p0, u8 *p1) {
    *(u32 *)p0 = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0x8) = *(u32 *)((u8 *)p1 + 0x8);
}

#pragma thumb reset
