#ifndef LIBS_DWC_UTIL_UTIL_AP_SCAN_H
#define LIBS_DWC_UTIL_UTIL_AP_SCAN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/mb/mb_wm.h"

typedef struct DWCUtilApEntry DWCUtilApEntry;
typedef struct DWCUtilApScanWork DWCUtilApScanWork;
typedef struct WMBssDesc WMBssDesc;
typedef struct WMScanExParam WMScanExParam;
typedef struct WMStartScanExCallback WMStartScanExCallback;

struct DWCUtilApEntry {
    /* 000 */ u8 ssid[0x20];
    /* 020 */ u8 bssid[6];  /* all zero = free entry */
    /* 026 */ u16 linkLevel;
    /* 028 */ u8 security;  /* DWCUtilApSecurity */
    /* 029 */ u8 pad_29;
};

struct DWCUtilApScanWork {
    /* 000 */ u8 wmWork[0xf00];
    /* f00 */ u8 scanBuf[0x400];
    /* 1300 */ DWCUtilApEntry entries[20];
    /* 1648 */ WMScanExParam scanParam;
    /* 168c */ u16 wmState;  /* first field of WMStatus (7d0h bytes) from WM_ReadStatus; 2 = WM_STATE_IDLE */
    /* 168e */ u8 unk_168e[0x7ce];
    /* 1e5c */ u8 isStopping;  /* the callback ignores everything once set */
    /* 1e5d */ u8 pad_1e5d[3];
};

struct WMStartScanExCallback {
    /* 000 */ u16 apiid;
    /* 002 */ u16 errcode;
    /* 004 */ u16 unk_4;
    /* 006 */ u16 unk_6;
    /* 008 */ u16 state;  /* 5: an access point was found */
    /* 00a */ u16 channelList;  /* channel that was scanned, as a bit */
    /* 00c */ u16 reserved;
    /* 00e */ u16 bssDescCount;
    /* 010 */ WMBssDesc *bssDesc[16];
    /* 050 */ u16 linkLevel[16];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kWpaOui_util_ap_scan[];
extern u8 kZeroBssid_util_ap_scan[];
extern const WMScanExParam kScanParam_util_ap_scan;
extern DWCUtilApScanWork *sWork_util_ap_scan;

void DWCUtilApScan_Alloc(void);
void DWCUtilApScan_Free(void);
BOOL DWCUtilApScan_Start(void);
s32 DWCUtilApScan_StartScan(void);
BOOL DWCUtilApScan_Stop(void);
s32 DWCUtilApScan_GetResults(DWCUtilApEntry **out);
void DWCUtilApScan_WmCallback(u16 *msg);
void DWCUtilApScan_AddFoundAps(WMStartScanExCallback *scan);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_AP_SCAN_H */
