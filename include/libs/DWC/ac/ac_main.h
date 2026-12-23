#ifndef LIBS_DWC_AC_AC_MAIN_H
#define LIBS_DWC_AC_AC_MAIN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/wds/wds.h"

typedef struct ApKeyStrings ApKeyStrings;
typedef struct DWCACConfig DWCACConfig;
typedef struct DWCInetControl DWCInetControl;
typedef struct DWCNetcheckParam DWCNetcheckParam;
typedef struct DWCiAcControl DWCiAcControl;
typedef struct DWCiAcMemory DWCiAcMemory;
typedef struct DWCiAcSearch DWCiAcSearch;
typedef struct DWCiInet DWCiInet;
typedef struct SOCConfig SOCConfig;
typedef struct SpotAp SpotAp;
typedef struct SpotScan SpotScan;
typedef struct SpotScanResult SpotScanResult;
typedef struct W60Nib_0206ece4 W60Nib_0206ece4;
typedef struct W60Param_0206ece4 W60Param_0206ece4;
typedef struct WDSApInfo WDSApInfo;
typedef struct WdsApEntry WdsApEntry;
typedef struct WdsWork WdsWork;

#define WDS_GGID        0x857

typedef enum WepMode {
    WEP_MODE_NONE = 0,
    WEP_MODE_5_BYTES = 1,
    WEP_MODE_13_BYTES = 2,
    WEP_MODE_16_BYTES = 3
} WepMode;

typedef enum ApSelect {
    AP_SELECT_ALL = 0,
    AP_SELECT_USER1 = 1,
    AP_SELECT_USER2 = 2,
    AP_SELECT_USER3 = 3,
    AP_SELECT_USB = 4,
    AP_SELECT_SHOP = 5,
    AP_SELECT_FREESPOT = 6,
    AP_SELECT_WAYPORT = 7,
    AP_SELECT_NINTENDOWFC = 8
} ApSelect;

typedef enum DWCiAcState {
    AC_STATE_NULL = 0,
    AC_STATE_STARTUP = 1,
    AC_STATE_WAIT_IDLE = 2,
    AC_STATE_SEARCH_BROADCAST = 3,
    AC_STATE_SEARCH_DIRECTED = 4,
    AC_STATE_SEARCH_HIDDEN = 5,
    AC_STATE_SEARCH_DONE = 6,
    AC_STATE_PREPARE_CONNECT = 7,
    AC_STATE_CONNECT = 8,
    AC_STATE_DISCONNECT = 9,
    AC_STATE_SOC_STARTUP = 10,
    AC_STATE_SOC_CLEANUP = 11,
    AC_STATE_WAIT_IP = 12,
    AC_STATE_NETCHECK_START = 13,
    AC_STATE_NETCHECK_WAIT = 14,
    AC_STATE_SAVE_AP = 15,
    AC_STATE_CONNECTED = 16,
    AC_STATE_ERROR = 17,
    AC_STATE_ERROR_DONE = 18
} DWCiAcState;

typedef enum DWCAcStatus {
    AC_STATUS_IDLE = 0,
    AC_STATUS_SEARCHING = 1,
    AC_STATUS_CONNECTING = 2,
    AC_STATUS_TESTING = 3,
    AC_STATUS_CLEANING_UP = 4,
    AC_STATUS_CONNECTED = 5
} DWCAcStatus;

typedef enum DWCiAcError {
    AC_ERROR_WCM_FATAL = 0,
    AC_ERROR_WCM_STARTUP = 1,
    AC_ERROR_SOC_STARTUP = 2,
    AC_ERROR_NETCHECK_CREATE = 3,
    AC_ERROR_WCM_IRREGULAR = 4,
    AC_ERROR_NO_AP = 5,
    AC_ERROR_ALL_AP_FAILED = 6,
    AC_ERROR_UNK_7 = 7,
    AC_ERROR_UNK_8 = 8
} DWCiAcError;

typedef enum DWCiApType {
    AP_TYPE_USER1 = 0,
    AP_TYPE_USER2 = 1,
    AP_TYPE_USER3 = 2,
    AP_TYPE_USER1_AOSS = 3,
    AP_TYPE_USER2_AOSS = 4,
    AP_TYPE_USER3_AOSS = 5,
    AP_TYPE_USB = 6,
    AP_TYPE_SHOP = 7,
    AP_TYPE_FREESPOT = 8,
    AP_TYPE_WAYPORT = 9,
    AP_TYPE_NINTENDOWFC = 10
} DWCiApType;

typedef enum DWCApInfoType {
    DWC_APINFO_TYPE_USER0 = 0,
    DWC_APINFO_TYPE_USER1 = 1,
    DWC_APINFO_TYPE_USER2 = 2,
    DWC_APINFO_TYPE_USB = 3,
    DWC_APINFO_TYPE_SHOP = 4,
    DWC_APINFO_TYPE_FREESPOT = 5,
    DWC_APINFO_TYPE_WAYPORT = 6,
    DWC_APINFO_TYPE_NINTENDOWFC = 7,
    DWC_APINFO_TYPE_SPOT = 8,
    DWC_APINFO_TYPE_OTHER = 99
} DWCApInfoType;

typedef enum ApResult {
    AP_RESULT_UNTRIED = 0,
    AP_RESULT_FAILED = 1,
    AP_RESULT_LINK_LOST = 2,
    AP_RESULT_WRONG_KEY = 3,
    AP_RESULT_FULL = 4
} ApResult;

typedef enum AuthFailure {
    AUTH_FAILURE_NONE = 0,
    AUTH_FAILURE_ALGORITHM = 1,
    AUTH_FAILURE_WRONG_KEY = 2,
    AUTH_FAILURE_AP_FULL = 3,
    AUTH_FAILURE_OTHER = 4
} AuthFailure;

typedef enum DWCConnectInetState {
    DWC_CONNECTINET_STATE_NOT_INITIALIZED = 0,
    DWC_CONNECTINET_STATE_IDLE = 1,
    DWC_CONNECTINET_STATE_OPERATING = 2,
    DWC_CONNECTINET_STATE_OPERATED = 3,
    DWC_CONNECTINET_STATE_CONNECTED = 4,
    DWC_CONNECTINET_STATE_DISCONNECTING = 5,
    DWC_CONNECTINET_STATE_DISCONNECTED = 6,
    DWC_CONNECTINET_STATE_ERROR = 7,
    DWC_CONNECTINET_STATE_FATAL_ERROR = 8
} DWCConnectInetState;

typedef enum SpotStep {
    SPOT_STEP_NONE = 0,
    SPOT_STEP_SCANNING = 1,
    SPOT_STEP_FOUND = 2,
    SPOT_STEP_NOT_FOUND = 3,
    SPOT_STEP_FAILED = 4,
    SPOT_STEP_ABORTING = 5
} SpotStep;

typedef enum SpotScanState {
    SPOTSCAN_INIT = 0,
    SPOTSCAN_WAIT_INIT = 1,
    SPOTSCAN_START = 2,
    SPOTSCAN_WAIT_SCAN = 3,
    SPOTSCAN_SCANNED = 4,
    SPOTSCAN_END_SCAN = 5,
    SPOTSCAN_WAIT_END_SCAN = 6,
    SPOTSCAN_SELECT = 7,
    SPOTSCAN_WAIT_END = 8,
    SPOTSCAN_FINISHED = 9,
    SPOTSCAN_ERROR = 10,
    SPOTSCAN_FAILED = 11
} SpotScanState;

typedef enum SpotScanStatus {
    SPOTSCAN_BUSY = 1,
    SPOTSCAN_FOUND = 2,
    SPOTSCAN_NOT_FOUND = 3
} SpotScanStatus;

struct SOCConfig {
    /* 000 */ u32 vendor;  /* 0x01000000 in both objects, not read here */
    /* 004 */ void *(*alloc)(u32 name, u32 size);  /* name is 0 */
    /* 008 */ void (*free)(u32 name, void *p, u32 size);  /* name is 0 */
    /* 00c */ u32 flags;  /* 1 = use DHCP */
    /* 010 */ u32 hostAddr;  /* network order, used without DHCP */
    /* 014 */ u32 netmask;  /* network order */
    /* 018 */ u32 router;  /* network order */
    /* 01c */ u32 dns1;  /* network order */
    /* 020 */ u32 dns2;  /* network order */
    /* 024 */ u32 unk_24;  /* 0x1000 in both objects, not read by SOC_Startup */
    /* 028 */ u32 unk_28;  /* 0x1000 in both objects, not read by SOC_Startup */
    /* 02c */ u32 mtu;  /* to SOCLConfig.mtu */
    /* 030 */ u32 rwin;  /* to SOCLConfig.rwin */
};

struct ApKeyStrings {
    /* 000 */ s8 *shopLast;  /* 18 bytes, XOR after the permutation */
    /* 004 */ s8 *usbFirst;  /* d bytes */
    /* 008 */ s8 *shopFirst;  /* 18 bytes, XOR before the permutation */
    /* 00c */ s8 *usbLast;  /* d bytes */
};

typedef void *(*DWCAllocFn)(s32 name, u32 size);

typedef void (*DWCFreeFn)(s32 name, void *ptr, u32 size);

struct DWCACConfig {
    /* 000 */ DWCAllocFn alloc;
    /* 004 */ DWCFreeFn free;
    /* 008 */ u8 dmaNo;
    /* 009 */ u8 powerMode;
    /* 00a */ u8 apSelect;  /* ApSelect; the settings utility passes slot + 1 or 4 */
    /* 00b */ u8 skipNetcheck : 4;
    /* 00b */ u8 requireGoodLevel : 4;
    /* 00c */ u32 unk_0c;  /* stored only */
    /* 010 */ u8 unk_10;  /* stored only */
    /* 011 */ u8 pad_11[3];
};

struct DWCNetcheckParam {
    /* 000 */ DWCAllocFn alloc;
    /* 004 */ DWCFreeFn free;
    /* 008 */ u32 unk_8;
};

struct DWCiAcControl {
    /* 000 */ DWCAllocFn alloc;
    /* 004 */ DWCFreeFn free;
    /* 008 */ u8 allocatedBlocks;  /* masks 1, 2, 4, 8, 10 */
    /* 009 */ u8 state;  /* DWCiAcState */
    /* 00a */ u8 cleanupState;  /* state in which the error happened, then the state of the cleanup */
    /* 00b */ u8 isBeaconHeard : 4;
    /* 00b */ u8 hasIpConflict : 4;  /* 1 when CPSNoIpReasonCode is 4 (address conflict, seg49) after a failed test: code -52700 */
    /* 00c */ s32 error;  /* DWCiAcError */
    /* 010 */ s32 netcheckResult;  /* returnCode of the connection test, DWC_Netcheck_GetReturnCode: 0, -1 to -7 or an auth code */
    /* 014 */ u8 lastApResult;  /* ApResult at the furthest state */
    /* 015 */ u8 lastApType;  /* public type */
    /* 016 */ u8 furthestState;
    /* 017 */ u8 apType;  /* public type of the connection */
    /* 018 */ u8 spotInfo[10];  /* area digit and 9 characters */
    /* 022 */ u8 apTypeOverride;  /* 8 for a spot AP */
    /* 023 */ u8 wepMode;
    /* 024 */ u8 unk_24[0xa8];
};

struct DWCiAcMemory {
    /* 000 */ void *wcmWork;  /* mask 2, 2300 bytes */
    /* 004 */ SOCConfig *soc;  /* mask 4 */
    /* 008 */ DWCNetcheckParam *netcheck;  /* mask 8 */
    /* 00c */ DWCiAcControl *control;  /* mask 1 */
    /* 010 */ DWCiAcSearch *search;  /* mask 10 */
};

struct DWCiInet {
    /* 000 */ s32 firstError;  /* code of the first attempt, reported if the spot scan fails too */
    /* 004 */ DWCInetControl *control;
};

struct SpotScan {
    /* 000 */ SpotScanResult *result;
    /* 004 */ WdsWork *wdsWork;
    /* 008 */ s32 state;  /* SpotScanState */
};

struct WDSApInfo {
    /* 000 */ BOOL isValid;
    /* 004 */ u16 rssi;  /* converted level */
    /* 006 */ WdsApEntry entry;
    /* 076 */ u16 pad_76;
};

struct SpotScanResult {
    /* 000 */ SpotAp *output;
    /* 004 */ u64 startTick;  /* 4-byte aligned; first scan start, the scan is repeated for 3000 ms */
    /* 00c */ WDSApInfo aps[16];
    /* 78c */ s32 bestIndex;  /* 1 = none */
};

typedef void *(*W23AllocFn)(s32 heap, u32 size);

typedef void (*W23FreeFn)(s32 heap, void *ptr, u32 size);

struct W60Nib_0206ece4 {
    u8 lo : 4;
    u8 hi : 4;
};

struct W60Param_0206ece4 {
    W23AllocFn alloc;     /* 0x00 */
    W23FreeFn free;       /* 0x04 */
    u8 f8;                /* 0x08 */
    u8 f9;                /* 0x09 */
    u8 fa;                /* 0x0a */
    W60Nib_0206ece4 fb;   /* 0x0b */
    u32 fc;               /* 0x0c */
    u8 f10;               /* 0x10 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sMemory_ac_main[];

BOOL DWC_AC_Create(W60Param_0206ece4 *p);
s32 DWC_AC_Process(void);
s32 DWC_AC_GetStatus(void);
u8 DWC_AC_GetApType(void);
BOOL DWC_AC_GetApSpotInfo(void *dst);
s32 DWC_AC_GetApWepMode(void);
BOOL DWC_AC_Destroy(void);
void DWC_AC_SetSpecifyApEx(const u8 *name, void *b, s32 c, s32 unused, const void *key, s32 mode);
void DWC_AC_SetSpecifyAp(const u8 *name, const void *key, s32 type);
void DWCi_AC_InsertApInfo(s32 p0, s32 p1);
void DWCi_AC_unk_0206f094(void);
s32 DWCi_AC_AllocMemory(s32 mask, s32 arg);
void DWCi_AC_FreeMemory(s32 p0, s32 p1, s32 p2);
void DWCi_AC_FreeAllMemory(void);
s32 DWCi_AC_GetMemory(s32 p0);
void DWCi_AC_SetState(u8 st);
s32 DWCi_AC_GetState(void);
void DWCi_AC_SetError(s32 p0);
s32 DWCi_AC_GetError(void);
void DWCi_AC_SaveConnectedApType(u8 v);
void DWCi_AC_SaveWepMode(s32 p0);
s32 DWCi_AC_ToPublicApType(s32 p0);
void DWCi_AC_FreeWorkMemory(void);
s32 DWCi_AC_CheckDuplicateAp(void);
s32 DWCi_AC_unk_0206f3d0(void);
s32 DWCi_AC_unk_0206f3d4(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AC_AC_MAIN_H */
