/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02020f0c();

void func_02024978(s32 p0) {
    func_02020f0c(((u8 *)p0 + 0xc));
}

#pragma thumb reset
