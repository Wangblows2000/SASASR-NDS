/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a084();
s32 func_0208cc24();
void func_0208785c();
s32 func_0207f11c();

void func_02087838(void) {
    s32 t0 = func_0208a084();
    if (t0 == 0) {
        func_0208cc24(3, 0, 0x14, 8);
        func_0207f11c((u32)func_0208785c);
    }
}

#pragma thumb reset
