/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 strtod();

void atof(s32 p0) {
    strtod(p0, 0);
}

#pragma thumb reset
