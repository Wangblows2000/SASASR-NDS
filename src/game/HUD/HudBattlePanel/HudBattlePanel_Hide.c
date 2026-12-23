/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void HudBattlePanel_Hide(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x24);
        if (t0 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x24))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x24));
        }
        s32 t1 = *(u32 *)((u8 *)p0 + 0x18);
        if (t1 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0xc))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0xc));
        }
        s32 t2 = *(u32 *)((u8 *)p0 + 0x1c);
        if (t2 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t2 + 0x24))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x24));
        }
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + 0x24))(*(u32 *)((u8 *)p0 + 0x20), *(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)p0 + 0x20) + 0x24));
        *(u8 *)((u8 *)p0 + 0x7) = 0;
    }
}

#pragma thumb reset
