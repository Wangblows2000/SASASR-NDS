#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

BOOL DWCi_IsNodeListValid(void);
u8 *DWCi_NodeInfoList_GetByProfileId(u32);

u8 DWC_GetMyAID(void) {
    u8 *r;
    if (sWork_dwc_main.p == 0 || !DWCi_IsNodeListValid()) {
        return 0xff;
    }
    r = DWCi_NodeInfoList_GetByProfileId(sWork_dwc_main.p->unk64);
    if (r == 0) {
        return 0xff;
    }
    return r[0x16];
}

#pragma thumb reset
