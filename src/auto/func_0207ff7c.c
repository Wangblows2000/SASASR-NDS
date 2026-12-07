/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc24();
s32 func_0208d33c();
void func_0207ffa0();
s32 func_0207f11c();

void func_0207ff7c(void) {
    func_0208cc24(2, 0, 0x15, 8);
    func_0208d33c(0, 0x15);
    func_0207f11c((u32)func_0207ffa0);
}

#pragma thumb reset
