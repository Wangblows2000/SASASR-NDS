/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void HudItemPanel_Show(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) == 0) {
        if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
            s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
            if (t0 != 0) {
                ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
            }
            s32 t1 = *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x8) << 2)) + 0x18);
            if (t1 != 0) {
                ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x8))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x8));
            }
        }
        *(u8 *)((u8 *)p0 + 0x7) = 1;
    }
}

#pragma thumb reset
