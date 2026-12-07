/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
extern u8 data_021202c8[];
s32 func_0207c38c();
s32 func_0208cc24();
void func_02080750();
s32 func_0207f11c();

void func_02080710(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        s32 t1 = *(u8 *)((u8 *)data_021202c8 + 0x1);
        if (t1 != 0) {
            func_0207c38c(t1);
        }
        func_0208cc24(3, 1, 1, 8);
        func_0208cc24(3, 0, 0x14, 8);
        func_0207f11c((u32)func_02080750);
    }
}

#pragma thumb reset
