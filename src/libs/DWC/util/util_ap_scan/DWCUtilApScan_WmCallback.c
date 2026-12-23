#include <nitro/types.h>
#include <w29/wm360.h>

#pragma thumb on

void DWCUtilApScan_AddFoundAps(void);
BOOL DWCUtilApScan_StartScan(void);
void OS_Terminate(u16 *msg);

void DWCUtilApScan_WmCallback(u16 *msg) {
    if (msg[1] == 0 && sWork_util_ap_scan->f1e5c == 0 && msg[0] == 0x26) {
        switch (msg[4]) {
        case 5:
            DWCUtilApScan_AddFoundAps();
            DWCUtilApScan_StartScan();
            break;
        case 4:
            DWCUtilApScan_StartScan();
            break;
        default:
            OS_Terminate(msg);
            break;
        }
    }
}

#pragma thumb reset
