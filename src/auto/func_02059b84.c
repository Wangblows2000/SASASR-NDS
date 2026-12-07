/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c672c();

s32 func_02059b84(s32 p0) {
    func_020c672c(((u8 *)p0 + 0x210), 0xf);
    return 0;
}

#pragma thumb reset
