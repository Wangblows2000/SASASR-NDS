#include <nitro/types.h>
#include <w31/ctx454.h>

#pragma thumb on

u8 *DWCi_NodeInfoList_GetByIndex(s32);

u8 DWC_GetServerAID(void) {
    u8 *p = (u8 *)sWork_dwc_main.p;
    s32 st;
    u8 *r;
    if (p == 0 || (st = *(s32 *)(p + 0x96c)) == 0 || st == 9 || st == 10 || st == 11 || p[0x35d] == 0 || p[0x366] == 0) {
        return 0xff;
    }
    r = DWCi_NodeInfoList_GetByIndex(0);
    if (r == 0) {
        return 0xff;
    }
    return r[0x16];
}

#pragma thumb reset
