#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/NitroSDK/mi/mi_memory.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void AOSS_MemCpy(s32 p0, s32 p1, s32 p2) {
    MI_CpuCopy8((const void *)p1, (void *)p0, p2);
}

#pragma thumb reset
