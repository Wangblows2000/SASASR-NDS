/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sIsDispOn[];

s32 GX_IsDispOn(void) {
    return *(u16 *)sIsDispOn;
}

#pragma thumb reset
