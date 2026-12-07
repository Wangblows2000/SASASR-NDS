/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020af8ec();
s32 func_0209bd10();

void func_020b0118(void) {
    s32 t0 = func_020af8ec();
    if (t0 != 0) {
        s32 t1 = *(u32 *)t0;
        if (t1 != -1) {
            func_0209bd10(t1, -1);
        }
        *(u32 *)t0 = -1;
        *(u32 *)((u8 *)t0 + 0x10) = 4;
    }
}

#pragma thumb reset
