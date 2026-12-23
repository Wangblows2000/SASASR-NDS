/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 NetManager_InitDwc();
s32 ScriptVariant_SetInt();

void ScriptNet_InitDwc(s32 p0, s32 p1) {
    s32 t0 = NetManager_InitDwc(*(u32 *)data_027e018c);
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset
