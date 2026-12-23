// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/NitroSDK/mi/mi_memory.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void AOSS_MemSet(s32 p0, s32 p1) {
    ((s32 (*)())MI_CpuFill8)(p0, ((u32)((s32)p1 << 0x18) >> 0x18));
}

#pragma thumb reset
