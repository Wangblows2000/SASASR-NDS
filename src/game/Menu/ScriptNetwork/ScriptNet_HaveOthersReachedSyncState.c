/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEnd[];
s32 FrontEnd_HaveOthersReachedSyncState();
s32 ScriptVariant_SetInt();

void ScriptNet_HaveOthersReachedSyncState(s32 p0, s32 p1) {
    s32 t0 = FrontEnd_HaveOthersReachedSyncState(*(u32 *)gFrontEnd);
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
