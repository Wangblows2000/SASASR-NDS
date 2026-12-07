/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_0207c38c();
extern u8 data_021202c4[];
s32 func_0208cc24();
void func_0207fe40();
s32 func_0207f11c();

void func_0207fdfc(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        func_0207c38c();
        if (*(u8 *)data_021202c4 == 0) {
            func_0208cc24(3, 1, 1, 8);
        }
        func_0208cc24(3, 0, 0x15, 8);
        func_0207f11c((u32)func_0207fe40);
    }
}

#pragma thumb reset
