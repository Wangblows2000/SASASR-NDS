// bss: 0x0211dd58-0x0211dd60
#include <nitro/types.h>

#pragma thumb on

char sGameCodeString_dwc_platform[8] = {0};

void MI_CpuCopy8(const void *src, void *dst, u32 n);

char *DWCi_GetGameCodeString(void) {
    char *p = sGameCodeString_dwc_platform;
    MI_CpuCopy8((void *)0x02fffe0c, p, 4);
    sGameCodeString_dwc_platform[4] = 0;
    return p;
}

#pragma thumb reset
