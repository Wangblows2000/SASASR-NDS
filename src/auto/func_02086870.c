/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212032c[];
s32 func_020895fc();
s32 func_0207c410();
s32 func_0208cd54();
void func_0208689c();
s32 func_0207f11c();

void func_02086870(void) {
    s32 t0 = *(u8 *)((u8 *)*(u32 *)((u8 *)data_0212032c + 0x4) + 0x1d);
    if (t0 == 2) {
        func_020895fc(t0);
    }
    func_0207c410();
    func_0208cd54(8);
    func_0207f11c((u32)func_0208689c);
}

#pragma thumb reset
