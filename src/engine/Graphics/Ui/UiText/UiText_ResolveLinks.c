/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_Find();

void UiText_ResolveLinks(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x10);
    if (t0 != 0) {
        s32 t1 = UiObjectRegistry_Find(gUiObjects, t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x24) = t1;
        *(u32 *)((u8 *)p0 + 0xe0) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x24);
    }
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0xc);
    if (t2 != 0) {
        s32 t3 = UiObjectRegistry_Find(gUiObjects, t2);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x20) = t3;
        *(u32 *)((u8 *)p0 + 0xe4) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x20);
    }
}

#pragma thumb reset
