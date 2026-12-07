/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b2e54(u8 *p0) {
    return *(u8 *)((u8 *)p0 + 0x14);
}

#pragma thumb reset
