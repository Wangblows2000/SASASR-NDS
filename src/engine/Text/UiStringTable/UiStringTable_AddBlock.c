/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiStringTable_AddBlock(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p0;
    if (t0 == 0) {
        *(u32 *)p0 = p1;
        *(u32 *)((u8 *)p0 + 0x4) = p1;
        *(u32 *)p1 = 0;
        *(u32 *)((u8 *)p1 + 0x4) = 0;
        return;
    }
    *(u32 *)p1 = t0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)*(u32 *)p0 + 0x4) = (u32)p1;
    *(u32 *)p0 = (u32)p1;
}

#pragma thumb reset
