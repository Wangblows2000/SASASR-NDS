/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020d6724();
s32 func_020d6634();

void func_020d66dc(s32 p0) {
    func_020d6634(p0, 0x2ffffe8, (u32)func_020d6724, 1);
}

#pragma thumb reset
