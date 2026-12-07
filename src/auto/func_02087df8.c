/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212034c[];
s32 func_0207c3ac();
s32 func_02089298();
s32 func_02089254();
void func_02087e28();
s32 func_0207f11c();

void func_02087df8(void) {
    s32 t0 = *(u8 *)data_0212034c;
    if (t0 == 0) {
        s32 t1 = func_0207c3ac(t0);
        if (t1 == 0) {
            *(u8 *)data_0212034c = 2;
            func_02089298(2);
            func_02089254(7);
            func_0207f11c((u32)func_02087e28);
        }
    }
}

#pragma thumb reset
