/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208b284();
s32 func_0208ad44();

void func_0208b7c8(void) {
    s32 t0 = func_0208b284();
    if (t0 == 0) {
        func_0208ad44(0xa);
    }
}

#pragma thumb reset
