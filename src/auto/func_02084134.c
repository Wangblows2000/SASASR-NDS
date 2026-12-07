/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc24();
s32 func_0208d33c();
void func_0208416c();
s32 func_0207f11c();

void func_02084134(void) {
    func_0208cc24(2, 1, 1, 8);
    func_0208cc24(2, 0, 0x1d, 8);
    func_0208d33c(1, 1);
    func_0208d33c(0, 0x1d);
    func_0207f11c((u32)func_0208416c);
}

#pragma thumb reset
