/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad44();
extern u8 data_02120380[];
void func_0208add8();
s32 func_020debf4();
s32 func_0208ad94();

s32 func_0208ada8(void) {
    func_0208ad44(3);
    s32 t0 = func_020debf4((u32)func_0208add8, *(u32 *)((u8 *)data_02120380 + 0x4));
    if (t0 != 2) {
        func_0208ad94();
        func_0208ad44(9);
        return 0;
    }
    return 1;
}

#pragma thumb reset
