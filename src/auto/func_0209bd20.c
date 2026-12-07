/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b8b38();
s32 func_0209bcf0();

void func_0209bd20(void) {
    s32 t0 = func_020b8b38();
    func_0209bcf0(t0, -1);
}

#pragma thumb reset
