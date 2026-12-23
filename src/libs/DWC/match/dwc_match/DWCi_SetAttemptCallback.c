#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void DWCi_SetAttemptCallback(u32 a, const u8 *src, u32 c) {
    u8 *d;
    DWCi_GetMatchCnt()->unk7B8 = a;
    if (src != NULL) {
        d = DWCi_GetMatchCnt()->unk7BC.b;
        d[0] = src[0];
        d[1] = src[1];
        d[2] = src[2];
        d[3] = src[3];
    } else {
        d = DWCi_GetMatchCnt()->unk7BC.b;
        d[0] = 0;
        d[1] = 0;
        d[2] = 0;
        d[3] = 0;
    }
    DWCi_GetMatchCnt()->unk7C0 = c;
}

#pragma thumb reset
