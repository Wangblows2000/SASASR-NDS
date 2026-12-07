/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b8a58();
s32 func_0209bcf0();

void func_0209bd94(void) {
    s32 t0 = func_020b8a58();
    func_0209bcf0(t0, -1);
}

#pragma thumb reset
