/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208897c();
s32 func_0207cae0();

void func_0207cb20(void) {
    s32 t0 = func_0208897c();
    func_0207cae0((*(u8 *)(t0 + 0xf4) + 0x5));
}

#pragma thumb reset
