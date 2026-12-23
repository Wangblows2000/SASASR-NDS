/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiFonts[];
s32 UiFontList_AddBlock();

void UiFontHandler_Register(void) {
    UiFontList_AddBlock(gUiFonts);
}

#pragma thumb reset
