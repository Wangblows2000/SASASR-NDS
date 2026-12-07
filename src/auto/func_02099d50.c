/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_020d5174();

void func_02099d50(void) {
    s32 t0 = func_020996c0();
    *(u32 *)((u8 *)t0 + 0x5a8) = 0;
    s32 t1 = func_020996c0(t0);
    func_020d5174((t1 + 0x5ac), 0, 0x28);
}

#pragma thumb reset
