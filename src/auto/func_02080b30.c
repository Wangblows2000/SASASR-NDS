/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_0208cc24();
void func_02080b64();
s32 func_0207f11c();

void func_02080b30(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        func_0208cc24(3, 1, 0x3f, 0x40);
        func_0208cc24(3, 0, 0x3f, 0x40);
        func_0207f11c((u32)func_02080b64);
    }
}

#pragma thumb reset
