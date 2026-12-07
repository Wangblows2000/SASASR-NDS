/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_0208b1a8();
s32 func_020decfc();
s32 func_0208ad94();

s32 func_0208b18c(void) {
    s32 t0 = func_020decfc((u32)func_0208b1a8);
    if (t0 != 2) {
        func_0208ad94();
        return 0;
    }
    return 1;
}

#pragma thumb reset
