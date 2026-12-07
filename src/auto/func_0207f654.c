/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc24();
void func_0207f67c();
s32 func_0207f11c();

void func_0207f654(void) {
    func_0208cc24(3, 1, 0x3f, 0x14);
    func_0208cc24(3, 0, 0x3f, 0x14);
    func_0207f11c((u32)func_0207f67c);
}

#pragma thumb reset
