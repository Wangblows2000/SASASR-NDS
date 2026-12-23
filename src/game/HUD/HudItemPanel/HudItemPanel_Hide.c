/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void HudItemPanel_Hide(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
            s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
            if (t0 != 0) {
                ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0xc))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0xc));
            }
            s32 t1 = *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x8) << 2)) + 0x18);
            if (t1 != 0) {
                ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0xc))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0xc));
            }
        }
        *(u8 *)((u8 *)p0 + 0x7) = 0;
    }
}

#pragma thumb reset
