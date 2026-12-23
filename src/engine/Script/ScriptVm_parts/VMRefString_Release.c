// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "engine/Script/ScriptVm.h"
#include "engine/Script/ScriptHeap.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void VMRefString_Release(u8 *p0) {
    *(u16 *)p0 = (*(u16 *)p0 - 0x1);
    s32 t0 = *(u16 *)p0;
    if (t0 == 0) {
        ((s32 (*)())ScriptHeap_Free)(p0, t0);
    }
}

#pragma thumb reset
