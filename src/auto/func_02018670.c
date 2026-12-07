/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02018670(u8 *p0) {
    return *(u8 *)((u8 *)p0 + 0x11);
}

#pragma thumb reset
