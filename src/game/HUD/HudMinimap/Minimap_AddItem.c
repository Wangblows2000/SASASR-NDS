/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Minimap_AddItem(u8 *p0, u8 *p1) {
    if (*(u32 *)((u8 *)p1 + 0x4) == 1) {
        *(u32 *)p0 = (u32)p1;
        return;
    }
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x1c) + 0x1);
    *(u32 *)((u8 *)p0 + 0x1c) = t0;
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x24) + ((t0 - 0x1) << 2)) = (u32)p1;
}

#pragma thumb reset
