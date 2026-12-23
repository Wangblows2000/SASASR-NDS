/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNetStatus[];

void NetStatus_SetErrorText(s32 p0) {
    *(u32 *)((u8 *)sNetStatus + 0x4) = 2;
    *(u32 *)((u8 *)sNetStatus + 0x18) = p0;
    *(u32 *)((u8 *)sNetStatus + 0x14) = -1;
}

#pragma thumb reset
