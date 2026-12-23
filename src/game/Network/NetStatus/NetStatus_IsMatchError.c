/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNetStatus[];

s32 NetStatus_IsMatchError(void) {
    return *(u8 *)sNetStatus;
}

#pragma thumb reset
