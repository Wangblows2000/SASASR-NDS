/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 UiResourceHandlerMap_SetNodeParent();
s32 UiResourceHandlerMap_CopyNodeParent();

void UiResourceHandlerMap_RotateRight(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p0;
    if (*(u32 *)p1 == (s32)p0) {
        *(u32 *)p1 = t0;
    }
    *(u32 *)p0 = *(u32 *)((u8 *)t0 + 0x4);
    s32 t1 = *(u32 *)((u8 *)t0 + 0x4);
    if (t1 != 0) {
        UiResourceHandlerMap_SetNodeParent((t1 + 0x8), p0);
    }
    UiResourceHandlerMap_CopyNodeParent((t0 + 0x8), ((u8 *)p0 + 0x8));
    s32 t2 = (*(u32 *)((u8 *)p0 + 0x8) & ~1);
    if ((s32)p0 == *(u32 *)(*(u32 *)((u8 *)p0 + 0x8) & ~1)) {
        *(u32 *)t2 = t0;
    } else {
        *(u32 *)((u8 *)t2 + 0x4) = t0;
    }
    *(u32 *)((u8 *)t0 + 0x4) = (u32)p0;
    UiResourceHandlerMap_SetNodeParent(((u8 *)p0 + 0x8), t0);
}

#pragma thumb reset
