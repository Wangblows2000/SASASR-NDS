/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGXState[];

s32 GX_GetBankForBGExtPltt(void) {
    return *(u16 *)((u8 *)gGXState + 0xe);
}

#pragma thumb reset
