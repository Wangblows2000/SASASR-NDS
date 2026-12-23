/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNetStatus[];

s32 NetStatus_GetLeftPlayer(void) {
    return *(u8 *)((u8 *)sNetStatus + 0x3);
}

#pragma thumb reset
