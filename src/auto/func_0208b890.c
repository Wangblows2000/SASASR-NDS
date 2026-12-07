/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120380[];
s32 func_020d86f4();
s32 func_0208ad44();
void func_0208b2c8();
s32 func_020debc8();

s32 func_0208b890(void) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)data_02120380 + 0x4) + 0x40);
    if (t0 != 1) {
        func_020d86f4(t0);
    }
    func_0208ad44(3);
    s32 t1 = func_020debc8((u32)func_0208b2c8);
    if (t1 != 2) {
        func_0208ad44(9);
        return 0;
    }
    return 1;
}

#pragma thumb reset
