/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc24();
s32 func_0208d33c();
void func_02083428();
s32 func_0207f11c();

void func_020833f0(void) {
    func_0208cc24(2, 1, 1, 8);
    func_0208cc24(2, 0, 0x15, 8);
    func_0208d33c(1, 1);
    func_0208d33c(0, 0x15);
    func_0207f11c((u32)func_02083428);
}

#pragma thumb reset
