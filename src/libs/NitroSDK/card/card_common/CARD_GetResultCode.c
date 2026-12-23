/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 cardi_common[];

s32 CARD_GetResultCode(void) {
    return *(u32 *)*(u32 *)cardi_common;
}

#pragma thumb reset
