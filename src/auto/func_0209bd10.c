/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b8b40();
s32 func_0209bcf0();

void func_0209bd10(void) {
    s32 t0 = func_020b8b40();
    func_0209bcf0(t0, -1);
}

#pragma thumb reset
