#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

void DWCi_SpotScan_Abort(void);
s32 DWCi_SpotScan_Process(void);
void DWCi_SpotScan_Free(void);
BOOL DWC_AC_Destroy(void);
void OS_Sleep(u32 ms);

void DWC_CleanupInet(void) {
    W23Conn *w = sInet_dwc_connectinet.conn;
    if (w != NULL) {
        if (w->phase == 1) {
            if (w->step == 1) {
                DWCi_SpotScan_Abort();
                while ((u32)(DWCi_SpotScan_Process() - 2) > 2) {
                }
                DWCi_SpotScan_Free();
            }
            sInet_dwc_connectinet.conn = NULL;
        } else {
            while (!DWC_AC_Destroy()) {
                OS_Sleep(10);
            }
            sInet_dwc_connectinet.conn = NULL;
        }
    }
}

#pragma thumb reset
