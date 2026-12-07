/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207c3ac();
extern u8 data_021202ec[];
s32 func_0208e3c8();
s32 func_0207c410();
void func_02081c0c();
s32 func_0207f11c();

void func_02081a50(void) {
    s32 t0 = func_0207c3ac();
    if (t0 == 0) {
        s32 t1 = *(u32 *)((u8 *)data_021202ec + 0x4);
        if (t1 != 0) {
            func_0208e3c8(1, t1);
            *(u32 *)((u8 *)data_021202ec + 0x4) = 0;
            func_0207c410(0);
            func_0207f11c((u32)func_02081c0c);
        }
    }
}

#pragma thumb reset
