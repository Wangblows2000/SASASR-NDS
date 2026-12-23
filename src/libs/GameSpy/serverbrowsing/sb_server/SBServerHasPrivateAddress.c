/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SBServerHasPrivateAddress(u8 *p0) {
    if ((2 & *(u8 *)((u8 *)p0 + 0x15)) == 2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
