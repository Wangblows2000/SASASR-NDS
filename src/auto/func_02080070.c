/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_020d8478();
s32 func_020da5e8();

void func_02080070(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        s32 t1 = func_0208cc0c(0);
        if (t1 == 0) {
            func_020d8478(0x800000);
            func_020da5e8();
        }
    }
}

#pragma thumb reset
