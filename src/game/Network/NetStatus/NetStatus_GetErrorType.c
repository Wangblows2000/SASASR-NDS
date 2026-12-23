/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNetStatus[];

s32 NetStatus_GetErrorType(void) {
    return *(u32 *)((u8 *)sNetStatus + 0x4);
}

#pragma thumb reset
