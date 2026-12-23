#include <nitro/types.h>
#include <w32/tab61c.h>

#pragma thumb on

u8 DWCi_GetNewMatchKeyID(void) {
    u8 i;
    for (i = 0; i < 0x9a; i++) {
        if (sGameMatchKeys_dwc_match[i].unk0 == 0) {
            return (u8)(i + 100);
        }
    }
    return 0;
}

#pragma thumb reset
