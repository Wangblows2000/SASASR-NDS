/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sCardEnableFlag_card_common[];

void CARD_Enable(s32 p0) {
    *(u32 *)sCardEnableFlag_card_common = p0;
}

#pragma thumb reset
