/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sCardEnableFlag_card_common[];

s32 CARD_IsEnabled(void) {
    return *(u32 *)sCardEnableFlag_card_common;
}

#pragma thumb reset
