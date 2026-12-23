/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gGameData[];
s32 DWC_CheckHasProfile();
s32 ScriptVariant_SetInt();

void ScriptNet_HasWfcProfile(s32 p0, s32 p1) {
    s32 t0 = DWC_CheckHasProfile((*(u32 *)gGameData + 0x26c), *(u32 *)gGameData);
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
