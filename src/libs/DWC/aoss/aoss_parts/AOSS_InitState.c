// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void AOSS_InitState(u8 *p0) {
    ((s32 (*)())AOSS_MemSet)(sAossSessionId, 0, 8);
    *(u32 *)((u8 *)((u8 *)&sAossState) + 0x10) = 1;
    ((s32 (*)())AOSS_MemSet)(data_0211dd98, 0, 0x1c);
    *(u32 *)((u8 *)((u8 *)&sAossState) + 0x24) = (u32)((u8 *)p0 + 0x6);
    *(u32 *)((u8 *)((u8 *)&sAossState) + 0x28) = *(u16 *)((u8 *)p0 + 0x4);
    *(u32 *)((u8 *)((u8 *)&sAossState) + 0x2c) = (0xf & *(u16 *)p0);
    *(u8 *)((u8 *)((u8 *)&data_0211dd94) + 0x1d) = *(u8 *)((u8 *)p0 + 0x2);
    *(u32 *)((u8 *)((u8 *)&sAossState) + 0x30) = 0;
    *(u32 *)((u8 *)((u8 *)&sAossState) + 0x34) = 0xc0a80b01;
    *(u8 *)((u8 *)((u8 *)&data_0211dd94) + 0x1c) = 0;
}

#pragma thumb reset
