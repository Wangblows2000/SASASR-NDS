/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 __ieee754_log10();

void log10(void) {
    __ieee754_log10();
}

#pragma thumb reset
