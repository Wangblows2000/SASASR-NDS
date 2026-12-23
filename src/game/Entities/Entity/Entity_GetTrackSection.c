/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_GetTrackSection(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x8);
    }
    return -1;
}

#pragma thumb reset
