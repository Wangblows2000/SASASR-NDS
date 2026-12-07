/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02114600[];
s32 func_0200cc04();

void func_0200d260(void) {
    s32 t0 = *(u32 *)data_02114600;
    if (t0 != 0) {
        if (t0 != 0) {
            func_0200cc04(t0);
        }
    }
}

#pragma thumb reset
