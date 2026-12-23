#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

#pragma thumb on

void AOSS_FdZero(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u16 *)((u8 *)p0 + 0x4) = 0;
    *(u16 *)((u8 *)p0 + 0x6) = 0;
}

void AOSS_FdSet(s32 p0, u8 *p1) {
    *(u32 *)p1 = p0;
    *(u16 *)((u8 *)p1 + 0x4) = 1;
}

#pragma thumb reset

