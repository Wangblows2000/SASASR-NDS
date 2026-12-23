/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARD_GetRomHeader(void) {
    return 0x2fffa80;
}

#pragma thumb reset
