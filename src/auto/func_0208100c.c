/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc24();
void func_02081034();
s32 func_0207f11c();

void func_0208100c(void) {
    func_0208cc24(3, 1, 1, 8);
    func_0208cc24(3, 0, 0x15, 8);
    func_0207f11c((u32)func_02081034);
}

#pragma thumb reset
