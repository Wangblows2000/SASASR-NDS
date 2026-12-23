/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiObjects[];
s32 UiObjectRegistry_Find();

void UiParticles_ResolveLinks(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x8);
    if (t0 != 0) {
        s32 t1 = UiObjectRegistry_Find(gUiObjects, t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x18) = t1;
        *(u32 *)((u8 *)p0 + 0xe4) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x180) + 0x18);
    }
}

#pragma thumb reset
