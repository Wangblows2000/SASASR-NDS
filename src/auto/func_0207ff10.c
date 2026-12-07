/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207ff2c();
s32 func_0207c864();
s32 func_02089000();
void func_0207ff7c();
s32 func_0207f11c();

void func_0207ff10(void) {
    func_0207ff2c();
    func_0207c864(0x19);
    func_02089000();
    func_0207f11c((u32)func_0207ff7c);
}

#pragma thumb reset
