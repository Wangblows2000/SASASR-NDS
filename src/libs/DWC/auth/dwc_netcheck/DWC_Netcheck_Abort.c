#include <nitro/types.h>
#include <w24/mod2.h>

#pragma thumb on

void DWC_Http_Abort(u8 *o);
void DWC_Auth_Abort(void);
BOOL OS_IsThreadTerminated(void *p);
void OS_JoinThread(void *p);

void DWC_Netcheck_Abort(void) {
    if (sNetcheck_dwc_netcheck.ctx == NULL) {
        return;
    }
    if (sNetcheck_dwc_netcheck.obj != NULL) {
        DWC_Http_Abort(sNetcheck_dwc_netcheck.obj);
    }
    DWC_Auth_Abort();
    if (*(u32 *)(sNetcheck_dwc_netcheck.ctx + 0x1188) != 0 && !OS_IsThreadTerminated(sNetcheck_dwc_netcheck.ctx + 0x111c)) {
        OS_JoinThread(sNetcheck_dwc_netcheck.ctx + 0x111c);
    }
    *(s32 *)(sNetcheck_dwc_netcheck.ctx + 0x1004) = -7;
}

#pragma thumb reset
