/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120380[];
s32 func_020dfc20();
s32 func_0208ad94();

s32 func_0208b10c(void) {
    s32 t0 = func_020dfc20((*(u32 *)((u8 *)data_02120380 + 0x4) + 0x1e00), *(u32 *)((u8 *)data_02120380 + 0x4));
    if (t0 != 2) {
        func_0208ad94();
        return 0;
    }
    return 1;
}

#pragma thumb reset
