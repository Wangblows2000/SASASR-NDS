/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 default_link_is_on(void) {
    return 1;
}

#pragma thumb reset
