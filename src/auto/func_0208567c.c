/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc24();
void func_020856a4();
s32 func_0207f11c();

void func_0208567c(void) {
    func_0208cc24(3, 1, 1, 8);
    func_0208cc24(3, 0, 0x14, 8);
    func_0207f11c((u32)func_020856a4);
}

#pragma thumb reset
