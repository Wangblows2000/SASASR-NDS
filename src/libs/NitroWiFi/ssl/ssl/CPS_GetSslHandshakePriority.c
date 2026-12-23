/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 pairlist[];

s32 CPS_GetSslHandshakePriority(void) {
    return *(u32 *)((u8 *)pairlist + 0x4);
}

#pragma thumb reset
