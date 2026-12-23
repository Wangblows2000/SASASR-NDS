/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FSi_WriteDummyCallback(void) {
    return 4;
}

#pragma thumb reset
