#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

void AOSS_SetError(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&sAossState) + 0x10) = p0;
}

s32 AOSS_GetError(void) {
    return *(u32 *)((u8 *)((u8 *)&sAossState) + 0x10);
}

#pragma thumb reset

