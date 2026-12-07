/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020d6770();
s32 func_020d667c();

void func_020d6734(s32 p0) {
    func_020d667c(p0, 0x2ffffe0, (u32)func_020d6770);
}

#pragma thumb reset
