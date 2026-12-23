/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SaveCard_IsReady(s32 p0) {
    return *(u8 *)((u8 *)p0 + 0x20c);
}

#pragma thumb reset
