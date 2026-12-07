/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120454[];
s32 func_0209190c();

s32 func_0209195c(void) {
    s32 t0 = *(u32 *)((u8 *)data_02120454 + 0x4);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_0209190c(t0);
    if (t1 == 0xff) {
        return 0;
    }
    if (*(u8 *)((u8 *)*(u32 *)((u8 *)data_02120454 + 0x4) + 0x366) == 2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
