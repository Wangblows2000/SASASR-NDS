/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SBServerGetPublicQueryPortNBO(u8 *p0) {
    return *(u16 *)((u8 *)p0 + 0x4);
}

#pragma thumb reset
