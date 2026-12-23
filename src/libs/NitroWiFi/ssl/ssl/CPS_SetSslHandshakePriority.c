/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 pairlist[];

void CPS_SetSslHandshakePriority(s32 p0) {
    *(u32 *)((u8 *)pairlist + 0x4) = p0;
}

#pragma thumb reset
