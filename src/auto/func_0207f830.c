/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc24();
void func_0207f858();
s32 func_0207f11c();

void func_0207f830(void) {
    func_0208cc24(2, 1, 2, 0x14);
    func_0208cc24(2, 0, 2, 0x14);
    func_0207f11c((u32)func_0207f858);
}

#pragma thumb reset
