/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_VSNPrintf();

void OS_VSPrintf(s32 p0, s32 p1, s32 p2) {
    OS_VSNPrintf(p0, 0x7fffffff, p1, p2);
}

#pragma thumb reset
