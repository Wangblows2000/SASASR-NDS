/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02080a34();
s32 func_0207c864();
void func_02080a70();
s32 func_0207f11c();

void func_02080a1c(void) {
    func_02080a34();
    func_0207c864(0x1f);
    func_0207f11c((u32)func_02080a70);
}

#pragma thumb reset
