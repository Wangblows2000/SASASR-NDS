/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_02099af0();

void func_02099ac8(void) {
    s32 t0 = func_020996c0();
    func_02099af0((t0 + 0x554), 0x554);
}

#pragma thumb reset
