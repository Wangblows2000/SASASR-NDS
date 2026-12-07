/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120388[];
s32 func_0208a83c();

s32 func_0208bab0(void) {
    s32 t0 = *(u32 *)data_02120388;
    if (*(u8 *)((u8 *)*(u32 *)data_02120388 + 0xa90) == 5) {
        *(u8 *)((u8 *)t0 + 0xa90) = 6;
        func_0208a83c(0xa90, 6, t0);
        return 1;
    }
    return 0;
}

#pragma thumb reset
