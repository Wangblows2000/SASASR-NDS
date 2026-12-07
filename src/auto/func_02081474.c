/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a084();
extern u8 data_021202e4[];
s32 func_0208cc24();
void func_020814b0();
s32 func_0207f11c();

void func_02081474(void) {
    s32 t0 = func_0208a084();
    if (t0 == 0) {
        if (*(u8 *)((u8 *)data_021202e4 + 0x1) == 0) {
            func_0208cc24(3, 1, 1, 8);
        }
        func_0208cc24(3, 0, 0x15, 8);
        func_0207f11c((u32)func_020814b0);
    }
}

#pragma thumb reset
