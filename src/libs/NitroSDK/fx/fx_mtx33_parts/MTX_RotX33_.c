// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/NitroSDK/fx/fx_mtx33.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void MTX_RotX33_(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)p0 = 0x1000;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = p2;
    *(u32 *)((u8 *)p0 + 0x14) = p1;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x1c) = -(s32)p1;
    *(u32 *)((u8 *)p0 + 0x20) = p2;
}

#pragma thumb reset
