/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Entity_SetTrackSection(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        *(u32 *)((u8 *)t0 + 0x8) = p1;
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x4c);
    if (t1 != 0) {
        *(u32 *)((u8 *)t1 + 0x8) = p1;
    }
}

#pragma thumb reset
