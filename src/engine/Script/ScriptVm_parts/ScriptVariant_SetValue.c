// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void ScriptVariant_SetValue(u8 *p0, u8 *p1, s32 p2) {
    ((s32 (*)())ScriptVariant_Release)();
    s32 t0 = *(u32 *)p1;
    *(u32 *)((u8 *)p0 + 0x4) = p2;
    *(u32 *)p0 = t0;
    ScriptVariant_AddRef(p0);
}

#pragma thumb reset
