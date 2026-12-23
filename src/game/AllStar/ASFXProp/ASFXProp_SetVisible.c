/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_SetVisible();

void ASFXProp_SetVisible(u8 *p0, s32 p1) {
    s32 v0;
    if ((s32)p1 != 0) {
        s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x10);
        *(u32 *)((u8 *)t1 + 0x14) = 0;
        *(u32 *)((u8 *)t1 + 0x4) = 0;
        s32 t2 = *(u32 *)((u8 *)p0 + 0x40);
        *(u32 *)((u8 *)t2 + 0x78) = 0;
        v0 = t2;
    }
    Entity_SetVisible(p0, p1, v0);
}

#pragma thumb reset
