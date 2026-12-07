/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c784();

s32 func_0204a2ec(s32 p0) {
    func_0206c784(((u8 *)p0 + 0x4));
    return (s32)p0;
}

#pragma thumb reset
