/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEnd[];
s32 FrontEnd_SetSyncState();

void ScriptNet_SetSyncState(s32 p0, u8 *p1) {
    FrontEnd_SetSyncState(*(u32 *)gFrontEnd, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
