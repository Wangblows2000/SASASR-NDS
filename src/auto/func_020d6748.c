/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020d675c();
s32 func_020d66d0();

void func_020d6748(s32 p0) {
    func_020d66d0(p0, 0x2ffffe0, (u32)func_020d675c);
}

#pragma thumb reset
