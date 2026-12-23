#ifndef LIBS_NITROWIFI_WCM_WCM_APLIST_H
#define LIBS_NITROWIFI_WCM_WCM_APLIST_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct OSMutex OSMutex;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct SOCLCheckCount SOCLCheckCount;
typedef struct SOCLSocketCount SOCLSocketCount;
typedef struct UnkObj_020b57f4 UnkObj_020b57f4;
typedef struct W68Oui4 W68Oui4;
typedef struct W68Oui5 W68Oui5;
typedef struct WCMApList WCMApList;
typedef struct WCMApListEntry WCMApListEntry;
typedef struct WCMCpsifWork WCMCpsifWork;
typedef struct WCMGlobal WCMGlobal;
typedef struct WCMNotify WCMNotify;
typedef struct WCMWork WCMWork;
typedef struct WMBssDesc WMBssDesc;
typedef struct WMCallbackCommon WMCallbackCommon;
typedef struct WMDcfRecvBuf WMDcfRecvBuf;
typedef struct WMScanExParam WMScanExParam;
typedef struct WMStartDCFCallback WMStartDCFCallback;

#define WCM_OPTION_CHANNEL_MASK     0x00003ffe  /* bit n = channel n */
#define WCM_OPTION_CHANNEL_VALID    0x00008000
#define WCM_OPTION_POWER_ACTIVE     0x00010000  /* set: WM_StartConnectEx powerSave 0 */
#define WCM_OPTION_POWER_VALID      0x00020000
#define WCM_OPTION_AUTH_SHARED_KEY  0x00040000  /* set: authMode 1 */
#define WCM_OPTION_AUTH_VALID       0x00080000
#define WCM_OPTION_SCAN_ACTIVE      0x00100000  /* set: scanType 0 (active), clear: 1 (passive) */
#define WCM_OPTION_SCAN_VALID       0x00200000
#define WCM_OPTION_ROUND_NOTIFY     0x00400000  /* set: event 8 after each round of all channels */
#define WCM_OPTION_ROUND_VALID      0x00800000
#define WCM_OPTION_DEFAULT          0x00aaa082  /* channels 1, 7, 13, all other fields 0 */

typedef enum WCMPhase {
    WCM_PHASE_NULL = 0,
    WCM_PHASE_WAIT = 1,
    WCM_PHASE_WAIT_TO_IDLE = 2,
    WCM_PHASE_IDLE = 3,
    WCM_PHASE_IDLE_TO_WAIT = 4,
    WCM_PHASE_IDLE_TO_SCAN = 5,
    WCM_PHASE_SCAN = 6,
    WCM_PHASE_SCAN_TO_IDLE = 7,
    WCM_PHASE_IDLE_TO_DCF = 8,
    WCM_PHASE_DCF = 9,
    WCM_PHASE_DCF_TO_IDLE = 10,
    WCM_PHASE_FATAL_ERROR = 11,
    WCM_PHASE_IRREGULAR = 12,
    WCM_PHASE_TERMINATING = 13
} WCMPhase;

typedef enum WCMResult {
    WCM_RESULT_SUCCESS = 0,
    WCM_RESULT_FAILURE = 1,
    WCM_RESULT_PROGRESS = 2,
    WCM_RESULT_ACCEPT = 3,
    WCM_RESULT_REJECT = 4,
    WCM_RESULT_WMDISABLE = 5,
    WCM_RESULT_WORK_TOO_SMALL = 6,
    WCM_RESULT_FATAL_ERROR = 7
} WCMResult;

typedef enum WCMEvent {
    WCM_EVENT_NONE = 0,
    WCM_EVENT_STARTUP = 1,
    WCM_EVENT_CLEANUP = 2,
    WCM_EVENT_BEGIN_SEARCH = 3,
    WCM_EVENT_END_SEARCH = 4,
    WCM_EVENT_CONNECT = 5,
    WCM_EVENT_DISCONNECT = 6,
    WCM_EVENT_FOUND_AP = 7,
    WCM_EVENT_SCAN_ROUND = 8,
    WCM_EVENT_TERMINATE = 9
} WCMEvent;

typedef enum SOCLSocketType {
    SOCL_SOCKET_TCP = 0,
    SOCL_SOCKET_UDP = 1,
    SOCL_SOCKET_UDP_SEND = 2,
    SOCL_SOCKET_UNK_3 = 3,
    SOCL_SOCKET_TCP_DIRECT = 4
} SOCLSocketType;

struct SOCLCheckCount {
    /* 000 */ u32 noMemory;
    /* 004 */ u32 bufferFull;
};

struct SOCLSocketCount {
    /* 000 */ s32 tcp;
    /* 004 */ s32 udp;
};

struct WCMApListEntry {
    /* 000 */ u8 isUsed;
    /* 001 */ u8 pad_1;
    /* 002 */ u16 linkLevel;  /* second argument of WCMi_EntryApList: e->linkLevel[i] of the scan callback */
    /* 004 */ u32 index;  /* key of WCM_PointApList */
    /* 008 */ WCMApListEntry *prev;  /* older entry */
    /* 00c */ WCMApListEntry *next;  /* newer entry */
    /* 010 */ WMBssDesc bssDesc;
};

struct WCMApList {
    /* 000 */ u32 count;
    /* 004 */ WCMApListEntry *head;  /* oldest */
    /* 008 */ WCMApListEntry *tail;  /* newest */
    /* 00c */ WCMApListEntry entries[1];  /* (apListBufSize - c) / d0 */
};

typedef void (*WCMRecvDCFCallback)(const u8 *srcMac, const u8 *dstMac, const u8 *data, s32 length);

struct WCMCpsifWork {
    /* 000 */ u8 isInitialized;
    /* 001 */ u8 pad_1[0x3];
    /* 004 */ OSThreadQueue sendQueue;  /* sender sleeps here until the WM callback */
    /* 00c */ OSMutex mutex;  /* 02121b90; owner may be OS_IrqHandler */
    /* 024 */ u16 sendResult;  /* errcode of the WM_SetDCFData callback */
    /* 026 */ u8 pad_26[0x2];
    /* 028 */ WCMRecvDCFCallback recvCallback;
    /* 02c */ void (*sendCallback)(s32 result);  /* 0 or -5; only for an asynchronous send, not used */
    /* 030 */ u8 macAddress[6];  /* 02121bb4, own MAC, written but not read here */
};

struct WCMGlobal {
    /* 000 */ u8 defaultDevice;  /* never written, 0 */
    /* 001 */ u8 pad_1[0x3];
    /* 004 */ WCMWork *work;
};

typedef void (*WCMNotifyFunc)(WCMNotify *notify);

struct WCMWork {
    /* 000 */ u8 sendBuf[0x600];  /* frame of WCM_SendDCFData, at most 5e4 */
    /* 600 */ u8 recvBuf[0xc40];  /* scan buffer (400) or DCF receive buffer (2 * 620) */
    /* 1240 */ u8 wepKey[0x50];
    /* 1290 */ u8 wepMode;
    /* 1291 */ u8 wepKeyLength;
    /* 1292 */ u8 pad_1292[2];
    /* 1294 */ u8 pad_1294[0x2c];
    /* 12c0 */ u32 dmaNo;  /* 12c0..12cf: WCMConfig, buffer aligned */
    /* 12c4 */ WCMApList *apList;
    /* 12c8 */ u32 apListSize;
    /* 12cc */ u32 apListMode;
    /* 12d0 */ WCMNotifyFunc notify;
    /* 12d4 */ u32 option;  /* WCM_OPTION_ */
    /* 12d8 */ u16 scanTime;  /* maxChannelTime, 0: WM_GetDispersionScanPeriod(); nothing sets it but WCM_Init */
    /* 12da */ s16 pendingEvent;  /* WCMEvent, cleared by WcmNotify */
    /* 12dc */ u8 isApListLocked;
    /* 12dd */ u8 isResetting;  /* WM_Reset runs */
    /* 12de */ u8 phase;  /* WCMPhase */
    /* 12df */ u8 device;  /* 1: WM; other values give WCM_RESULT_FATAL_ERROR */
    /* 12e0 */ WMBssDesc bssDesc;  /* access point of the connection */
    /* 13a0 */ u8 wmWork[0xf00];  /* WM_Init */
    /* 22a0 */ WMScanExParam scanParam;
    /* 22e4 */ u32 scanCount;
    /* 22e8 */ u16 aid;  /* 1..2007 while connected, else 0 */
    /* 22ea */ u16 statusCode;  /* 802.11 status of a refused connection; 12 = rates not supported */
    /* 22ec */ u8 pad_22ec[0x14];
};

struct WMCallbackCommon {
    /* 000 */ u16 apiid;  /* 3 enable, 4 disable, 5 power on, 6 power off, 12 set DCF data, 19 beacon indication, 1d life time, 27 WEP key */
    /* 002 */ u16 errcode;  /* 0 success, 1 failed, 2 operating, 3 illegal state, 4 WM disabled, 8 FIFO */
    /* 004 */ u16 state;  /* indication callback: 16 or 25; DCF: e start, f receive */
    /* 006 */ u16 reason;
};

struct WMDcfRecvBuf {
    /* 000 */ u8 pad_0[6];
    /* 006 */ u16 length;
    /* 008 */ u8 pad_8[6];
    /* 00e */ u16 rateRssi;  /* high byte: RSSI */
    /* 010 */ u8 pad_10[8];
    /* 018 */ u8 destAddr[6];
    /* 01e */ u8 srcAddr[6];
    /* 024 */ u8 pad_24[8];
    /* 02c */ u8 data[4];
};

struct WMStartDCFCallback {
    /* 000 */ u16 apiid;
    /* 002 */ u16 errcode;
    /* 004 */ u16 state;
    /* 006 */ u16 unk_6;
    /* 008 */ WMDcfRecvBuf *recvBuf;
};

struct W68Oui4 { u8 b[4]; };

struct W68Oui5 { u8 b[5]; };

struct UnkObj_020b57f4 {
    u8 pad0[4];
    u8 f4[0x3c - 4];
    u16 f3c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern const W68Oui4 kWcmWpaOui;
extern const W68Oui5 kWcmWmmOui;

void WCM_ClearApList(void);
u32 WCM_CountApList(void);
BOOL WCM_LockApList(BOOL set);
void WCM_PointApList(void);
s32 WCMi_PointApList(s32 p0);
void WCMi_EntryApList(UnkObj_020b57f4 *o, u16 id);
WCMApListEntry *WcmAllocApList(void);
s32 WcmGetLastApList(void);
WCMApListEntry *WcmSearchApList(void *key);
WCMApListEntry *WcmSearchIndexedApList(u32 key);
void WcmAppendApList(WCMApListEntry *e);
void WCMi_CopyBssDesc(WMBssDesc *src, WMBssDesc *dst);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_WCM_WCM_APLIST_H */
