/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void ghiCallProgressCallback(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        ((s32 (*)())t0)(*(u32 *)((u8 *)p0 + 0x4), *(u32 *)((u8 *)p0 + 0x10), p1, p2, *(u32 *)((u8 *)p0 + 0x124), *(u32 *)((u8 *)p0 + 0x128), *(u32 *)((u8 *)p0 + 0x48));
    }
}

#pragma thumb reset
