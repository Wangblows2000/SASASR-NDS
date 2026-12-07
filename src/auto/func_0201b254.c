/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e006c[];
s32 func_0201b5f0();

void func_0201b254(s32 p0, u8 *p1) {
    if (*(u32 *)((u8 *)p1 + 0x4) != 0) {
        s32 t0 = *(u32 *)((u8 *)*(u32 *)data_027e006c + 0x77c);
        if (t0 != 0) {
            if (t0 != 1) {
                func_0201b5f0(p0, p1, 0, 0);
            }
        }
    }
}

#pragma thumb reset
