/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void UiObjectDefList_RemoveBlock(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x4);
    s32 t1 = *(u32 *)p1;
    if (t0 != 0) {
        *(u32 *)t0 = t1;
    } else {
        *(u32 *)p0 = t1;
    }
    s32 t2 = *(u32 *)p1;
    if (t2 != 0) {
        *(u32 *)((u8 *)t2 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    } else {
        *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    }
    *(u32 *)p1 = 0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
}

#pragma thumb reset
