/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void HudEliminatorPanel_Show(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) == 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x18);
        if (t0 != 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x20))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x20));
        }
        *(u8 *)((u8 *)p0 + 0x7) = 1;
    }
}

#pragma thumb reset
