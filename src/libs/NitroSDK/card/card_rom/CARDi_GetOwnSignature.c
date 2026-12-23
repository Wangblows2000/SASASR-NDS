/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sOwnSignature_card_rom[];

s32 CARDi_GetOwnSignature(void) {
    return (s32)sOwnSignature_card_rom;
}

#pragma thumb reset
