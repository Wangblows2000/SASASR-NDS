/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02085580();
s32 func_0207cb20();
s32 func_02088d10();
void func_020855e8();
s32 func_0207f11c();

void func_02085564(void) {
    func_02085580();
    func_0207cb20();
    func_02088d10();
    func_0207f11c((u32)func_020855e8);
}

#pragma thumb reset
