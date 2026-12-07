/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020800bc();
s32 func_0207cae0();
s32 func_0207c708();
s32 func_0208010c();
void func_02080258();
s32 func_0207f11c();

void func_02080094(void) {
    func_020800bc();
    func_0207cae0(0x11);
    func_0207c708(0x3a, -1, 0);
    func_0208010c();
    func_0207f11c((u32)func_02080258);
}

#pragma thumb reset
