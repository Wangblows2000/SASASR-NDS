/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206f9e8(u8 *p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xb) << 0x1c) >> 0x1c) == 0) {
        return -50099;
    }
    return -51099;
}

#pragma thumb reset
