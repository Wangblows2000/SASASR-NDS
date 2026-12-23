// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void AOSS_FreeWlanInfo(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sAossState) + 0xc);
    s32 v1;
    if (t0 != 0) {
        ((s32 (*)())AOSS_Free)(t0);
        *(u32 *)((u8 *)((u8 *)&sAossState) + 0xc) = 0;
        v1 = 0;
    }
    s32 t2 = *(u32 *)((u8 *)((u8 *)&sAossState) + 0x4);
    if (t2 != 0) {
        ((s32 (*)())AOSS_Free)(t2, v1);
        *(u32 *)((u8 *)((u8 *)&sAossState) + 0x4) = 0;
    }
}

#pragma thumb reset
