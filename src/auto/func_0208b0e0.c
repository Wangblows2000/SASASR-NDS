/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208ad44();
extern u8 data_02120380[];
s32 func_020dfc0c();
s32 func_0208ad94();

s32 func_0208b0e0(void) {
    func_0208ad44(6);
    s32 t0 = func_020dfc0c((*(u32 *)((u8 *)data_02120380 + 0x4) + 0x1e00), 0xd);
    if (t0 != 2) {
        func_0208ad94();
        return 0;
    }
    return 1;
}

#pragma thumb reset
