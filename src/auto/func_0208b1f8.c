/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad44();
void func_0208b21c();
s32 func_020df26c();
s32 func_0208ad94();

s32 func_0208b1f8(void) {
    func_0208ad44(3);
    s32 t0 = func_020df26c((u32)func_0208b21c);
    if (t0 != 2) {
        func_0208ad94();
        return 0;
    }
    return 1;
}

#pragma thumb reset
