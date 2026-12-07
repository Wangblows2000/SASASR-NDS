/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d95f0();
s32 func_020d94a4();
s32 func_020d95ac();

void func_020c79e8(void) {
    s32 t0 = func_020d95f0();
    func_020d94a4(1);
    func_020d95ac(t0);
}

#pragma thumb reset
