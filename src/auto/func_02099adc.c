/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_02099afc();

void func_02099adc(void) {
    s32 t0 = func_020996c0();
    func_02099afc((t0 + 0x554), 0x554);
}

#pragma thumb reset
