/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void MinimapItem_Show(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        if (*(u8 *)p0 == 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
            s32 t1 = *(u32 *)((u8 *)p0 + 0x4);
            if (t1 != 4) {
                if (t1 != 6) {
                    if (t1 != 7) {
                        *(u8 *)p0 = 1;
                    }
                }
            }
        }
    }
}

#pragma thumb reset
