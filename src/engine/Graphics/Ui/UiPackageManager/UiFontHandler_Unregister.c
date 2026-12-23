/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gUiFonts[];
s32 UiFontList_RemoveBlock();

void UiFontHandler_Unregister(void) {
    UiFontList_RemoveBlock(gUiFonts);
}

#pragma thumb reset
