/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNetStatus[];

void NetStatus_SetIgnoreDisconnects(s32 p0) {
    *(u8 *)((u8 *)sNetStatus + 0x2) = p0;
}

#pragma thumb reset
