/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc24();
s32 func_0208d33c();
void func_0207f9d0();
s32 func_0207f11c();

void func_0207f998(void) {
    func_0208cc24(2, 1, 1, 8);
    func_0208cc24(2, 0, 0x14, 8);
    func_0208d33c(1, 1);
    func_0208d33c(0, 0x14);
    func_0207f11c((u32)func_0207f9d0);
}

#pragma thumb reset
