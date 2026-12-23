/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void G3C_UpdateGXDLInfo(u8 *p0, s32 p1) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x4) + ((s32)p1 << 2));
    s32 t1 = *(u32 *)p0;
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    *(u32 *)p0 = (t1 + 0x1);
    if ((3 & (t1 + 0x1)) == 0) {
        if (*(u32 *)((u8 *)p0 + 0x10) != 0) {
            *(u32 *)((u8 *)p0 + 0x4) = (t0 + 0x4);
            *(u32 *)t0 = 0;
            *(u32 *)((u8 *)p0 + 0x10) = 0;
        }
        s32 t2 = *(u32 *)((u8 *)p0 + 0x4);
        *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + 0x4);
        *(u32 *)p0 = t2;
    }
}

#pragma thumb reset
