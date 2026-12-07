/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_0207c790();
s32 func_0208d388();
s32 func_0207f128();
void func_020864cc();
s32 func_0207f11c();

void func_020856a4(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        s32 t1 = func_0208cc0c(0);
        if (t1 == 0) {
            func_0207c790();
            func_0208d388(1, 1);
            func_0208d388(0, 0x14);
            func_0207f128(2, 1);
            func_0207f11c((u32)func_020864cc);
        }
    }
}

#pragma thumb reset
