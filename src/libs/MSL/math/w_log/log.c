/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 __ieee754_log();

void log(void) {
    __ieee754_log();
}

#pragma thumb reset
