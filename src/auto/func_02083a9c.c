/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02083ab4();
s32 func_02083b04();
void func_02083d1c();
s32 func_0207f11c();

void func_02083a9c(void) {
    func_02083ab4();
    func_02083b04();
    func_0207f11c((u32)func_02083d1c);
}

#pragma thumb reset
