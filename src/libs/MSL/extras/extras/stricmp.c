/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 __stricmp();

void stricmp(void) {
    __stricmp();
}

#pragma thumb reset
