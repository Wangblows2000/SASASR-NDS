/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_0208d388();
s32 func_0207f128();
void func_02087264();
s32 func_0207f11c();

void func_0208785c(void) {
    s32 t0 = func_0208cc0c(0);
    if (t0 == 0) {
        func_0208d388(0, 0x14);
        func_0207f128(0, 1);
        func_0207f11c((u32)func_02087264);
    }
}

#pragma thumb reset
