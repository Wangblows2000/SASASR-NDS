/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120374[];
void func_02089b5c();
s32 func_020ded24();

s32 func_02089a94(void) {
    s32 t0 = func_020ded24((u32)func_02089b5c, (*(u32 *)data_02120374 + 0x1374));
    if (t0 == 2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
