/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 memset();

void MD5_memset(void) {
    memset();
}

#pragma thumb reset
