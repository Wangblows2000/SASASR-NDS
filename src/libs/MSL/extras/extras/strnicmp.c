/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 __strnicmp();

void strnicmp(void) {
    __strnicmp();
}

#pragma thumb reset
