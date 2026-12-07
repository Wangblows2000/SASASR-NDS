/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208b2fc();
s32 func_0208b890();
extern u8 data_02120388[];

s32 func_0208c0ac(void) {
    s32 t0 = func_0208b2fc();
    if (t0 == 1) {
        func_0208b890();
        *(u8 *)((u8 *)*(u32 *)data_02120388 + 0xa90) = 1;
        return 1;
    }
    return 0;
}

#pragma thumb reset
