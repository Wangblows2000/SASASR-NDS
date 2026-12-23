#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

s32 DWCi_AC_GetError(void);
s32 DWCi_AC_GetFatalErrorCode(void);
s32 DWCi_AC_GetWcmErrorCode(void);
s32 DWCi_AC_GetNoApErrorCode(void *p);
s32 DWCi_AC_GetConnectErrorCode(void *p);

s32 DWCi_AC_GetErrorCode(void) {
    void *p = DWCi_AC_GetMemory(1);
    s32 k = DWCi_AC_GetError();
    if (k < 4) {
        return DWCi_AC_GetFatalErrorCode();
    }
    if (k < 5) {
        return DWCi_AC_GetWcmErrorCode();
    }
    if (k == 5) {
        return DWCi_AC_GetNoApErrorCode(p);
    }
    if (k == 7) {
        return -0xc5a7;
    }
    if (k == 8) {
        return -0xc60b;
    }
    return DWCi_AC_GetConnectErrorCode(p);
}

#pragma thumb reset
