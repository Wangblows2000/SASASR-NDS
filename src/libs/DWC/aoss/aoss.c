#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"
#include "libs/DWC/aoss/aoss_wlan.h"

#pragma thumb on

void AOSS_Alloc(s32 p0) {
    ((s32 (*)())*(u32 *)sAossDriver)(p0, *(u32 *)sAossDriver);
}

void AOSS_Free(s32 p0) {
    ((s32 (*)())*(u32 *)data_0211eb4c)(p0, *(u32 *)data_0211eb4c);
}

#pragma thumb reset

