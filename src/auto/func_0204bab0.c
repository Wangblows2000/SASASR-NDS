/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c784();
s32 func_020544cc();

s32 func_0204bab0(s32 p0) {
    func_0206c784(((u8 *)p0 + 0x40));
    func_020544cc(((u8 *)p0 + 0x8));
    return (s32)p0;
}

#pragma thumb reset
