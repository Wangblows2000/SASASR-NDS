#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

void DWCi_SpotScan_Abort(void);
s32 DWCi_SpotScan_Process(void);
void DWCi_SpotScan_Free(void);
BOOL DWC_AC_Destroy(void);

BOOL DWC_CleanupInetAsync(void) {
    W23Conn *w = sInet_dwc_connectinet.conn;
    if (w == NULL) {
        return TRUE;
    }
    if (w->phase == 8) {
        return TRUE;
    }
    if (w->phase == 1) {
        if (w->step == 1) {
            DWCi_SpotScan_Abort();
            sInet_dwc_connectinet.conn->step = 5;
            return FALSE;
        }
        if (w->step == 5) {
            s32 r = DWCi_SpotScan_Process();
            if (r == 1) {
                return FALSE;
            }
            if ((u32)(r - 2) <= 2) {
                DWCi_SpotScan_Free();
            }
        }
        sInet_dwc_connectinet.conn = NULL;
        return TRUE;
    }
    w->phase = 5;
    if (DWC_AC_Destroy()) {
        sInet_dwc_connectinet.conn = NULL;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
