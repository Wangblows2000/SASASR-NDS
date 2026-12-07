/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208abb4();
s32 func_020d4190();
s32 func_0208a648();
s32 func_020d86f4();

void func_0208a618(s32 p0, s32 p1) {
    func_0208abb4(2);
    s32 t0 = func_020d4190(p1);
    if (t0 != 0) {
        func_0208abb4(7);
        return;
    }
    s32 t1 = func_0208a648(p0);
    if (t1 == 0) {
        func_020d86f4();
    }
}

#pragma thumb reset
