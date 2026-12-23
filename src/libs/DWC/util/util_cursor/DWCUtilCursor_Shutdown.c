/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilCursor_Hide();
extern u8 sSprites_util_cursor[];
s32 DWCUtilHeap_FreeAndClear();

void DWCUtilCursor_Shutdown(void) {
    DWCUtilCursor_Hide();
    DWCUtilHeap_FreeAndClear(sSprites_util_cursor);
}

#pragma thumb reset
