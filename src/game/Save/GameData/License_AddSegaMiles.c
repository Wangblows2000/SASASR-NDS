/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void License_AddSegaMiles(u8 *p0, s32 p1) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x10) + (s32)p1);
    *(u32 *)((u8 *)p0 + 0x10) = t0;
    if ((u32)t0 >= (u32)0x5f5e0ff) {
        *(u32 *)((u8 *)p0 + 0x10) = 0x5f5e0ff;
    }
}

#pragma thumb reset
