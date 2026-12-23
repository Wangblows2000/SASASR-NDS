/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEnd[];
s32 FrontEnd_SetClearEvents();

void ScriptNet_KeepEvents(void) {
    FrontEnd_SetClearEvents(*(u32 *)gFrontEnd, 0);
}

#pragma thumb reset
