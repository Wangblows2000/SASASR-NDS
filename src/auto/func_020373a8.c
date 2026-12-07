/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_020e04d4();

void func_020373a8(void) {
    s32 v0 = *(u16 *)0x2fffc40;
    if (*(u16 *)0x2fffc40 == 2) {
        v0 = 1;
    } else {
        v0 = 0;
    }
    if (v0 == 0) {
        s32 t1 = *(u8 *)((u8 *)*(u32 *)data_027e0064 + 0x11c);
        s32 t2 = *(u32 *)data_027e0064;
        if (t1 != 0) {
            func_020e04d4(t1, t2);
        }
    }
}

#pragma thumb reset
