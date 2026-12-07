/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad44();
extern u8 data_02120380[];
void func_0208b620();
s32 func_020deb58();
s32 func_0208ad94();

s32 func_0208b5ec(void) {
    func_0208ad44(3);
    s32 t0 = func_020deb58((*(u32 *)((u8 *)data_02120380 + 0x4) + 0x80), (u32)func_0208b620, 2);
    if (t0 != 2) {
        func_0208ad94();
        func_0208ad44(0xa);
        return 0;
    }
    return 1;
}

#pragma thumb reset
