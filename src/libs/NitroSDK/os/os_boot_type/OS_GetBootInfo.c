/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_GetBootInfo(void) {
    return 0x2fffc40;
}

#pragma thumb reset
