/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_GetMacAddress();

s32 RakuRaku_GetMacAddress(void) {
    OS_GetMacAddress();
    return 1;
}

#pragma thumb reset
