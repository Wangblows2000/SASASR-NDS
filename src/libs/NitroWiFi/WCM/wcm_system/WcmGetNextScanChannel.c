#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

u32 WCM_GetAllowedChannel(void);

u16 WcmGetNextScanChannel(int base) {
    int i;
    for (i = 0; i < 13; i++) {
        int ch = (base + i) % 13;
        if ((wcmw.ctx->f12d4 & (1 << (ch + 1))) && (WCM_GetAllowedChannel() & (1 << ch))) {
            break;
        }
    }
    return (base + i) % 13 + 1;
}

#pragma thumb reset
