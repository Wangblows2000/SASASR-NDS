#include <nitro/types.h>
#include <w29/wm374.h>

#pragma thumb on

void DWCUtilUsbSearch_WatchConnectors(u16 *msg);
void DWCUtilUsbSearch_RecordConnectors(u16 *msg);
void DWCUtilUsbSearch_StartScan(void);
void OS_Terminate(u16 *msg);

void DWCUtilUsbSearch_WmCallback(u16 *msg) {
    if (msg[1] == 0) {
        if (sWork_util_usb_search->f1b94 != 0) {
            if (msg[0] == 2) {
                sWork_util_usb_search->f1b94 = 2;
            }
        } else if (msg[0] == 0x26) {
            switch (msg[4]) {
            case 5:
                if (sWork_util_usb_search->f1b96 != 0) {
                    DWCUtilUsbSearch_WatchConnectors(msg);
                } else {
                    DWCUtilUsbSearch_RecordConnectors(msg);
                }
                DWCUtilUsbSearch_StartScan();
                break;
            case 4:
                DWCUtilUsbSearch_StartScan();
                break;
            default:
                OS_Terminate(msg);
                break;
            }
        }
    }
}

#pragma thumb reset
