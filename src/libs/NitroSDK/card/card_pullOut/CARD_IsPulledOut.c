/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sPulledOutState_card_pullOut[];

s32 CARD_IsPulledOut(void) {
    return *(u32 *)((u8 *)sPulledOutState_card_pullOut + 0x4);
}

#pragma thumb reset
