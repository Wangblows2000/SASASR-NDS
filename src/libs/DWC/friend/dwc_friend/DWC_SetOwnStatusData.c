#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

BOOL DWCi_CheckLogin(void);
s32 DWC_Base64Encode(u32, u32, char *, u32);
s32 DWCi_SetGPStatus(s32, u32, const char *);

BOOL DWC_SetOwnStatusData(u32 a0, u32 a1) {
    char buf[0x100];
    s32 n;
    BOOL r;
    if (sWork_dwc_friend.ctx == 0 || !DWCi_CheckLogin()) {
        return FALSE;
    }
    n = DWC_Base64Encode(a0, a1, buf, 0xff);
    if (n == -1) {
        return FALSE;
    }
    r = FALSE;
    buf[n] = 0;
    if (DWCi_SetGPStatus(-1, 0, buf) == 0) {
        r = TRUE;
    }
    return r;
}

#pragma thumb reset
