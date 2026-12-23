/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NetStatus_IsMatchError();
s32 ScriptVariant_SetInt();

void ScriptNet_IsMatchError(s32 p0, s32 p1) {
    s32 t0 = NetStatus_IsMatchError();
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
