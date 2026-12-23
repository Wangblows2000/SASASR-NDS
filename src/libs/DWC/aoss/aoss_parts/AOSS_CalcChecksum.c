// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 AOSS_CalcChecksum(s32 p0, s32 p1) {
    s32 t0 = AOSS_UpdateCrc32(-1, (const u8 *)p0, p1, 0, (u32 *)sAossCrc32Table);
    return ((u32)((t0 ^ -1) << 0x18) >> 0x18);
}

#pragma thumb reset
