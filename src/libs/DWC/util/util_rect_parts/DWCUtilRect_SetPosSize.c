// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/util/util_rect.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void DWCUtilRect_SetPosSize(u8 *p0, u8 *p1, u8 *p2) {
    u16 t0 = *(u16 *)p0;
    u16 t1 = *(u16 *)((u8 *)p0 + 0x2);
    u16 t2 = *(u16 *)p1;
    *(u16 *)p2 = t0;
    *(u16 *)((u8 *)p2 + 0x2) = t1;
    *(u16 *)((u8 *)p2 + 0x4) = (t0 + t2);
    u16 t3 = *(u16 *)((u8 *)p1 + 0x2);
    *(u16 *)((u8 *)p2 + 0x6) = (t1 + t3);
}

#pragma thumb reset
