#include <nitro/types.h>
#include "engine/Audio/iSAL1_Item.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 _ZdlPv();

s32 iSAL1_Item_deletingDtor(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
    _ZdlPv(p0, 0);
    return (s32)p0;
}

#pragma thumb reset
