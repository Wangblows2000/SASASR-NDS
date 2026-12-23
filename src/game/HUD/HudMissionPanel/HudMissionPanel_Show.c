/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void HudMissionPanel_Show(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) == 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
        if (t0 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
        }
        s32 t1 = *(u32 *)((u8 *)p0 + 0x14);
        if (t1 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x20))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x20));
        }
        s32 t2 = *(u32 *)((u8 *)p0 + 0x18);
        if (t2 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t2 + 0x20))(t2, *(u32 *)((u8 *)*(u32 *)t2 + 0x20));
        }
        *(u8 *)((u8 *)p0 + 0x7) = 1;
    }
}

#pragma thumb reset
