/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strtol();

void atoi(s32 p0) {
    strtol(p0, 0, 0xa);
}

#pragma thumb reset
