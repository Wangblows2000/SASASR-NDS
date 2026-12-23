#include <nitro/types.h>
#include "libs/DWC/util/util_ap_scan.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/DWC/util/util_select_method.h"
#include "libs/MSL/common/mem.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/wm/wm_standard.h"
#include "libs/NitroSDK/wm/wm_sync.h"

typedef struct UnkInfo_02088810 UnkInfo_02088810;

struct UnkInfo_02088810 {
    u8 n;
    u8 pad[3];
    DWCUtilSelectMethodWork el[0x10];
};

#pragma thumb on

BOOL DWCUtilApScan_Start(void) {
    MIi_CpuClear16(0, sWork_util_ap_scan->entries, sizeof(sWork_util_ap_scan->entries));
    if (((s32 (*)(void *, void (*)(void *), s32))WM_Initialize)(sWork_util_ap_scan, ((void (*)(void *))DWCUtilApScan_WmCallback), 3) != 2) {
        return FALSE;
    }
    do {
        WM_ReadStatus((s32)&sWork_util_ap_scan->wmState);
    } while (sWork_util_ap_scan->wmState != 2);
    sWork_util_ap_scan->scanParam = kScanParam_util_ap_scan;
    sWork_util_ap_scan->scanParam.scanBuf = sWork_util_ap_scan->scanBuf;
    sWork_util_ap_scan->scanParam.maxChannelTime = WM_GetDispersionScanPeriod();
    if (DWCUtilApScan_StartScan()) {
        return TRUE;
    }
    return FALSE;
}

s32 DWCUtilApScan_StartScan(void) {
    s32 t0 = WM_StartScanEx((void *)(u32)DWCUtilApScan_WmCallback, (const WMScanExParam *)(*(u32 *)((u8 *)&sWork_util_ap_scan) + 0x1648));
    if (t0 == 2) {
        return 1;
    }
    return 0;
}

BOOL DWCUtilApScan_Stop(void) {
    sWork_util_ap_scan->isStopping = 1;
    WM_ReadStatus((s32)&sWork_util_ap_scan->wmState);
    if (sWork_util_ap_scan->wmState != 2) {
        if (WM_Reset((s32)DWCUtilApScan_WmCallback) != 2) {
            return FALSE;
        }
        do {
            WM_ReadStatus((s32)&sWork_util_ap_scan->wmState);
        } while (sWork_util_ap_scan->wmState != 2);
    }
    if (WM_End((s32)DWCUtilApScan_WmCallback) != 2) {
        return FALSE;
    }
    return TRUE;
}

s32 DWCUtilApScan_GetResults(DWCUtilApEntry **out) {
    s32 n = 0;
    DWCUtilApEntry *base = sWork_util_ap_scan->entries;
    s32 i;
    *out = base;
    for (i = 0; i < 20; i++) {
        if (memcmp(base[i].bssid, kZeroBssid_util_ap_scan, 6) != 0) {
            n++;
        }
    }
    return n;
}

void DWCUtilApScan_WmCallback(u16 *msg) {
    if (msg[1] == 0 && sWork_util_ap_scan->isStopping == 0 && msg[0] == 0x26) {
        switch (msg[4]) {
        case 5:
            ((void (*)(void))DWCUtilApScan_AddFoundAps)();
            DWCUtilApScan_StartScan();
            break;
        case 4:
            DWCUtilApScan_StartScan();
            break;
        default:
            ((void (*)(u16 *))OS_Terminate)(msg);
            break;
        }
    }
}

void DWCUtilApScan_AddFoundAps(WMStartScanExCallback *scan) {
    DWCUtilApEntry *list = (DWCUtilApEntry *)((*(u8 * *)&sWork_util_ap_scan) + 0x1300);
    s32 i;
    WMBssDesc *b;
    s32 j;
    DWCUtilApEntry *e;
    s32 n;
    UnkInfo_02088810 info;

    DC_InvalidateRange((*(u8 * *)&sWork_util_ap_scan) + 0xf00, 0x400);
    for (i = 0; i < scan->bssDescCount; i++) {
        b = scan->bssDesc[i];
        if (b->ssid[0] == 0 || b->gameInfoLength != 0) {
            continue;
        }
        for (j = 0; j < 0x14; j++) {
            if (memcmp(b->bssid, list[j].bssid, 6) == 0) {
                break;
            }
        }
        if (j == 0x14) {
            for (j = 0; j < 0x14; j++) {
                if (memcmp(list[j].bssid, kZeroBssid_util_ap_scan, 6) == 0) {
                    break;
                }
            }
            if (j == 0x14) {
                return;
            }
        }
        e = &list[j];
        MI_CpuCopy8(b->bssid, e->bssid, 6);
        MI_CpuCopy8(b->ssid, e->ssid, 0x20);
        e->linkLevel = scan->linkLevel[i];
        if (!(b->capaInfo & 0x10)) {
            e->security = 0;
            continue;
        }
        e->security = 1;
        ((void (*)(UnkInfo_02088810 *, WMBssDesc *))WM_GetOtherElements)(&info, b);
        n = info.n;
        for (j = 0; j < n; j++) {
            if ((u8)info.el[j].lowerItem == 0x30) {
                e->security = 2;
                break;
            }
            if ((u8)info.el[j].lowerItem == 0xdd && (u8)info.el[j].item >= 4 &&
                memcmp(info.el[j].highlightPalette, kWpaOui_util_ap_scan, 4) == 0) {
                e->security = 2;
                break;
            }
        }
    }
}

#pragma thumb reset

