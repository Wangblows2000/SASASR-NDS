/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207c410();
extern u8 data_021202ec[];
s32 func_0208e3e0();
s32 func_0208cd54();
void func_02081aac();
s32 func_0207f11c();

void func_02081a80(void) {
    func_0207c410();
    s32 t0 = *(u32 *)((u8 *)data_021202ec + 0x4);
    if (t0 != 0) {
        func_0208e3e0(1, t0);
    }
    func_0208cd54(8);
    func_0207f11c((u32)func_02081aac);
}

#pragma thumb reset
