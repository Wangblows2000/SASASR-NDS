/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARD_GetOwnRomHeader(void) {
    return 0x2fffe00;
}

#pragma thumb reset
