/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_Find();

void UiMessageBox_ResolveLinks(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x3c);
    if (t0 != 0) {
        s32 t1 = UiObjectRegistry_Find(gUiObjects, t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x64) = t1;
    }
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0x4);
    if (t2 != 0) {
        s32 t3 = UiObjectRegistry_Find(gUiObjects, t2);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0xc) = t3;
        *(u32 *)((u8 *)p0 + 0xe4) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x11c) + 0xc);
    }
}

#pragma thumb reset
