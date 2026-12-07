/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a074();
void func_02081424();
s32 func_0207f11c();

void func_02081408(void) {
    s32 t0 = func_0208a074();
    if (t0 != -2) {
        func_0207f11c((u32)func_02081424, -2);
    }
}

#pragma thumb reset
