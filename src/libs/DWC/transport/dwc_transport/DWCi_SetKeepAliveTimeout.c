#include <nitro/types.h>
#include <w33/trans.h>

#pragma thumb on

BOOL DWCi_SetKeepAliveTimeout(u32 v) {
    if (sTransWork_dwc_transport == NULL || v == 0) {
        return FALSE;
    }
    sTransWork_dwc_transport->unk724 = v;
    return TRUE;
}

#pragma thumb reset
