/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_02089e50();
void func_02085654();
s32 func_0207f11c();

void func_02085620(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        s32 t1 = func_0208cc0c(0);
        if (t1 == 0) {
            func_02089e50(0x44, 5, 1, -1, 0);
            func_0207f11c((u32)func_02085654);
        }
    }
}

#pragma thumb reset
