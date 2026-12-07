/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad44();
void func_0208b2a8();
s32 func_020deba4();
s32 func_0208ad94();

s32 func_0208b284(void) {
    func_0208ad44(3);
    s32 t0 = func_020deba4((u32)func_0208b2a8);
    if (t0 != 2) {
        func_0208ad94();
        return 0;
    }
    return 1;
}

#pragma thumb reset
