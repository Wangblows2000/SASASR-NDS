#include <nitro/types.h>

#pragma thumb on

extern void *sConnections_dwc_main[];

s32 DWCi_GetFreeConnectionIndex(void) {
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if (sConnections_dwc_main[i] == 0) {
            return i;
        }
    }
    return -1;
}

#pragma thumb reset
