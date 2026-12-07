/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212170c[];
s32 func_0209ae30();

void func_020af9b4(void) {
    s32 t0 = *(u32 *)data_0212170c;
    if (t0 != 0) {
        func_0209ae30(t0);
        *(u32 *)data_0212170c = 0;
    }
}

#pragma thumb reset
