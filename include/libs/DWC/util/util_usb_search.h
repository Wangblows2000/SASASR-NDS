#ifndef LIBS_DWC_UTIL_UTIL_USB_SEARCH_H
#define LIBS_DWC_UTIL_UTIL_USB_SEARCH_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilUsbConnector DWCUtilUsbConnector;
typedef struct UnkCfg_02089994 UnkCfg_02089994;
typedef struct W62Bss W62Bss;
typedef struct W62ScanMsg W62ScanMsg;
typedef struct W62Wm374_DWCUtilUsbSearch_DecideTask W62Wm374_DWCUtilUsbSearch_DecideTask;

struct DWCUtilUsbConnector {
    /* 000 */ u8 mac[6];  /* all zero = free entry */
    /* 006 */ u8 isAccepting;  /* bit 0 of SSID byte 9 when it was first seen */
};

struct W62Wm374_DWCUtilUsbSearch_DecideTask {
    u8 pad0[0xf00];
    u8 ff00[0x400];          /* 0xf00 */
    DWCUtilUsbConnector peer[0x10];      /* 0x1300 */
    void (*cb)(s32 a);       /* 0x1370 */
    u8 pad1374[0x1b88 - 0x1374];
    u64 f1b88;               /* 0x1b88 */
    u32 f1b90;
    u8 f1b94;
    u8 f1b95;
    u8 f1b96;
};

struct W62Bss {
    u8 pad0[4];
    u8 mac[6];
    u8 pada[2];
    u8 fc[8];
    u8 pad14;
    u8 f15;
};

struct W62ScanMsg {
    u8 pad0[0xe];
    u16 count;
    W62Bss *bss[0x10];
};

struct UnkCfg_02089994 {
    void *buf;
    u32 f4;
    u16 f8;
    u8 fa[0xa];
    u8 f14[8];
    u8 f1c;
    u8 f1d;
    u8 f1e[2];
    u8 f20[0x24];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kEmptyMac_util_usb_search[];
extern u8 kSsidPrefix_util_usb_search[];
extern const UnkCfg_02089994 kScanParam_util_usb_search;
extern W62Wm374_DWCUtilUsbSearch_DecideTask *sWork_util_usb_search;

BOOL DWCUtilUsbSearch_Start(void (*cb)(s32));
s32 DWCUtilUsbSearch_StartScan(void);
BOOL DWCUtilUsbSearch_Stop(void);
void DWCUtilUsbSearch_SetCallback(s32 p0);
void DWCUtilUsbSearch_WmCallback(u16 *msg);
void DWCUtilUsbSearch_RecordConnectors(W62ScanMsg *msg);
void DWCUtilUsbSearch_WatchConnectors(W62ScanMsg *msg);
void DWCUtilUsbSearch_DecideTask(void *task);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_USB_SEARCH_H */
