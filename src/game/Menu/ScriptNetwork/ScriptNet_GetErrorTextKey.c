/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEnd[];
s32 NetStatus_GetErrorTextKey();
s32 ScriptVariant_SetUint();

void ScriptNet_GetErrorTextKey(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)gFrontEnd;
    if (t0 != 0) {
        s32 t1 = NetStatus_GetErrorTextKey(t0);
        ScriptVariant_SetUint(((u8 *)p1 + 0x14), t1);
    }
}

#pragma thumb reset
