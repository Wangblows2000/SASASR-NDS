/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020d6714();
s32 func_020d6688();

void func_020d66fc(s32 p0) {
    func_020d6688(p0, 0x2ffffe8, (u32)func_020d6714, 1);
}

#pragma thumb reset
