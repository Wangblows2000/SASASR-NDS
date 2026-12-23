/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_GetLinkType();
s32 DWC_GetNumConnectionHost();
s32 ScriptVariant_SetInt();

void ScriptNet_GetConnectedHostCount(s32 p0, s32 p1) {
    s32 t0 = NetManager_GetLinkType(*(u32 *)data_027e018c);
    if (t0 == 3) {
        s32 t1 = DWC_GetNumConnectionHost();
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), t1);
    }
}

#pragma thumb reset
