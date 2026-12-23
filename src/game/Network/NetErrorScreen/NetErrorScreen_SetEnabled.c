/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNetErrorScreenEnabled[];

void NetErrorScreen_SetEnabled(s32 p0) {
    *(u8 *)sNetErrorScreenEnabled = p0;
}

#pragma thumb reset
