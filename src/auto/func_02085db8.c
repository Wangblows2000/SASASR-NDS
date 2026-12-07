/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_0208d0dc();
s32 func_0207c790();
s32 func_0208d388();
s32 func_0207f128();
s32 func_0207f150();
void func_020876e8();
s32 func_0207f11c();

void func_02085db8(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        s32 t1 = func_0208cc0c(0);
        if (t1 == 0) {
            func_0208d0dc(0);
            func_0207c790();
            func_0208d388(1, 1);
            func_0208d388(0, 0x15);
            func_0207f128(0, 0);
            func_0207f150(0, 1);
            func_0207f11c((u32)func_020876e8);
        }
    }
}

#pragma thumb reset
