/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_Sleep();

void msleep(void) {
    OS_Sleep();
}

#pragma thumb reset
