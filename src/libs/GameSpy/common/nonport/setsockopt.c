/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CheckRcode();

void setsockopt(void) {
    CheckRcode(0, -1);
}

#pragma thumb reset
