// bss: 0x0211dd58-0x0211dd60
#include <nitro/types.h>
#include "libs/DWC/base/dwc_platform.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

char sGameCodeString_dwc_platform[8] = {0};

char *DWCi_GetGameCodeString(void) {
    char *p = sGameCodeString_dwc_platform;
    MI_CpuCopy8((void *)0x02fffe0c, p, 4);
    sGameCodeString_dwc_platform[4] = 0;
    return p;
}

#pragma thumb reset
