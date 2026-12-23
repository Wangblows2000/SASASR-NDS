#ifndef LIBS_NITROSDK_MB_MB_WM_H
#define LIBS_NITROSDK_MB_MB_WM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/DWC/ac/ac_error.h"
#include "libs/NitroSDK/mb/mb_task.h"
#include "libs/NitroSDK/mb/types.h"
#include "libs/NitroSDK/wm/wm_standard.h"

typedef struct Arg_020d3150 Arg_020d3150;
typedef struct Arg_020d3688 Arg_020d3688;
typedef struct Bss_020d3688 Bss_020d3688;
typedef struct MBCommPRecvBufs MBCommPRecvBufs;
typedef struct MBCommPWork MBCommPWork;
typedef struct MBCommonWork MBCommonWork;
typedef struct MBFileWork MBFileWork;
typedef struct MBParentInfo MBParentInfo;
typedef struct MBUserInfo MBUserInfo;
typedef struct MBWmParam MBWmParam;
typedef struct MBWmStatics MBWmStatics;
typedef struct MBiTaskInfo MBiTaskInfo;
typedef struct MbCtx_w48 MbCtx_w48;
typedef struct UnkCtx_021295f0 UnkCtx_021295f0;
typedef struct UnkP_020d3db8 UnkP_020d3db8;
typedef struct UnkQ_020d3db8 UnkQ_020d3db8;
typedef struct UnkStruct_020d3644 UnkStruct_020d3644;
typedef struct WMBssDesc WMBssDesc;
typedef struct WMGameInfo WMGameInfo;
typedef struct WMParentParam WMParentParam;
typedef struct WMScanExParam WMScanExParam;

struct WMScanExParam {
    /* 000 */ void *scanBuf;
    /* 004 */ u16 scanBufSize;  /* 400 */
    /* 006 */ u16 channelList;  /* allowed channels, WM_GetAllowedChannel */
    /* 008 */ u16 maxChannelTime;  /* dispersion scan period, WM_GetDispersionScanPeriod */
    /* 00a */ u8 bssid[6];  /* ff x 6 */
    /* 010 */ u16 scanType;  /* 1 = passive */
    /* 012 */ u16 ssidLength;  /* seg61 */
    /* 014 */ u8 ssid[0x20];
    /* 034 */ u16 ssidMatchLength;
    /* 036 */ u8 unk_36[0xe];
};

struct MBCommPRecvBufs {
    /* 000 */ u8 pieces[15][32];  /* child - 1 */
    /* 1e0 */ u32 receivedMask[15];
};

typedef void (*MBCommPStateCallback)(u16 childAid, u32 state, void *arg);

struct MBCommPWork {
    /* 000 */ u8 sendBuf[0x400];
    /* 400 */ u8 recvBuf[0xf00];  /* MP receive buffer given to WM */
    /* 1300 */ MBUserInfo user;  /* of the parent */
    /* 1316 */ u16 isInitialized;  /* set by MB_Init, cleared at the end */
    /* 1318 */ u32 blockSize;  /* parent send size - 6 */
    /* 131c */ BOOL isStartMPBusy;  /* WM_StartMPEx was called, no answer yet */
    /* 1320 */ BOOL isFromIdle;  /* WM stays initialised after the end */
    /* 1324 */ u8 unk_1324[0x1c];
    /* 1340 */ MBUserInfo childUser[15];  /* index child - 1, as all arrays of 15 */
    /* 148a */ u16 childVersion[15];
    /* 14a8 */ u32 childGgid[15];
    /* 14e4 */ MBCommPStateCallback stateCallback;
    /* 14e8 */ u32 childState[15];  /* MBCommPState; some code reads it as an array from 14e4 indexed by aid */
    /* 1524 */ u8 fileCount;
    /* 1525 */ u8 currentFile;
    /* 1526 */ s8 childFile[15];  /* 1 = none */
    /* 1535 */ u8 childCount;  /* accepted children */
    /* 1536 */ u16 childMask;
    /* 1538 */ MBCommPRecvBufs recvPieces;
    /* 1754 */ u16 childRequest[15];  /* MBCommUserRequest */
    /* 1772 */ MBUserInfo childUserCopy;  /* result of MB_CommGetChildUser */
    /* 1788 */ MBFileWork files[16];
    /* 74c8 */ BOOL isPxiTag15Ready;  /* PXI_IsCallbackReady(15, ARM7); then 1964h cycles are waited after a send to one child */
    /* 74cc */ u8 unk_74cc[0x14];
    /* 74e0 */ u8 taskWork[0x800];  /* MBiTaskWork and stack */
    /* 7ce0 */ MBiTaskInfo task;  /* cache reload */
};

struct MBParentInfo {
    /* 000 */ WMBssDesc bssDesc;
    /* 0c0 */ u8 unk_c0[0xa];
    /* 0ca */ u8 bssid[6];
    /* 0d0 */ u16 channel;
    /* 0d2 */ u16 linkLevel;
    /* 0d4 */ u8 unk_d4[0x22];
    /* 0f6 */ u16 gameInfoLength;
    /* 0f8 */ struct WMGameInfo gameInfo;
    /* 178 */ u8 unk_178[8];
};

typedef void (*MBCallback)(u16 type, void *arg);

struct MBCommonWork {
    /* 000 */ WMParentParam parentParam;
    /* 040 */ u8 sendBuf[0x4c0];  /* MP send buffer given to WM */
    /* 500 */ u16 parentSendSize;  /* default 100h */
    /* 502 */ u16 childSendSize;  /* 8 */
    /* 504 */ void *recvBuf;  /* MBCommPWork.recvBuf */
    /* 508 */ void (*wmCallback)(void *arg);  /* MBi_ParentCallback */
    /* 50c */ u8 isMPBusy;  /* MP data is being sent */
    /* 50d */ u8 isStarted;
    /* 50e */ u8 unk_50e[0xa];
    /* 518 */ u16 sendBufSize;
    /* 51a */ u16 recvBufSize;
    /* 51c */ MBCallback callback;  /* MBi_CommParentCallback */
    /* 520 */ WMBssDesc *connectTarget;
    /* 524 */ u16 mode;  /* 1 parent, 2 child */
    /* 526 */ u16 isEnding;
    /* 528 */ u16 isMPStarted;
    /* 52a */ u16 peerMask;  /* connected children, or 1 when connected to a parent */
    /* 52c */ u16 isManualSend;  /* tentative; 1 = WM_StartMPEx with frequency 0; always 1 here */
    /* 52e */ u8 pad_52e[2];
    /* 530 */ u16 userName[4];  /* receives the user name; up to 10 characters are written, see notes.md */
    /* 538 */ u16 defaultGameName[8];  /* tentative; "multiboot", up to 16 characters are written */
    /* 548 */ u16 unk_548;  /* cleared at the start */
    /* 54a */ u8 unk_54a[0x96];
    /* 5e0 */ u16 parentInfoCount;
    /* 5e2 */ u16 myAid;
    /* 5e4 */ BOOL isScanning;
    /* 5e8 */ BOOL isScanChannelAuto;  /* next channel before every scan */
    /* 5ec */ s32 lastFoundParent;
    /* 5f0 */ u8 unk_5f0[0x10];
    /* 600 */ MBParentInfo parentInfo[16];
};

struct MBWmParam {
    /* 000 */ u16 mpLifeTime;  /* 28h; order from the WM_SetLifeTime call (table, cam, frame, mp) = +4, +2, +6, +0 */
    /* 002 */ u16 camLifeTime;  /* 28h */
    /* 004 */ u16 tableNumber;  /* ffff */
    /* 006 */ u16 frameLifeTime;  /* 5 */
    /* 008 */ u32 powerSave;  /* 1, argument of WM_StartParentEx */
    /* 00c */ const u16 *defaultGameName;  /* "multiboot"; MB_Init moves it on */
    /* 010 */ u32 ggidFilterValue;  /* ffffffff */
    /* 014 */ u32 ggidFilterMask;  /* ffffffff; a parent is skipped when (ggid & mask) == (value & mask) */
};

struct MBWmStatics {
    /* 000 */ u16 dmaNo;
    /* 002 */ u8 pad_2[0x2];
    /* 004 */ void *wmBuffer;  /* for WM_Initialize */
    /* 008 */ BOOL isGgidFilterOn;  /* child only; never set in the code that is left */
    /* 00c */ MBCommonWork *common;  /* work rounded up to 20 */
    /* 010 */ MBCommPWork *parent;  /* 10 = 02129600 */
};

struct MbCtx_w48 {
    u16 h0;
    u16 pad2;
    void *p4;
    u32 pad8;
    u8 *work;
    u8 *p10;
};

struct UnkP_020d3db8 {
    u8 pad0[8];
    u32 f8;        /* 0x008 */
    u16 fc;        /* 0x00c */
    u16 fe;        /* 0x00e */
    u16 f10;       /* 0x010 */
    u16 f12;       /* 0x012 */
    u16 f14;       /* 0x014 */
    u16 f16;       /* 0x016 */
    u16 f18;       /* 0x018 */
    u8 pad1a[0x500 - 0x1a];
    u16 f500;      /* 0x500 */
    u16 f502;      /* 0x502 */
    void *f504;    /* 0x504 */
    u8 pad508[4];
    u8 f50c;       /* 0x50c */
    u8 f50d;       /* 0x50d */
    u8 pad50e[0x518 - 0x50e];
    u16 f518;      /* 0x518 */
    u16 f51a;      /* 0x51a */
    u8 pad51c[0x52c - 0x51c];
    u16 f52c;      /* 0x52c */
    u8 pad52e[2];
    u16 f530[4];   /* 0x530 */
    u16 f538[16];  /* 0x538 */
};

struct UnkQ_020d3db8 {
    u8 pad0[0x400];
    u8 f400[0x1300 - 0x400];
    MBUserInfo cfg;  /* 0x1300 */
    u16 busy;             /* 0x1316 */
    u8 pad1318[4];
    u32 f131c;            /* 0x131c */
};

struct UnkCtx_021295f0 {
    u16 f0;
    u8 pad2[0xa];
    UnkP_020d3db8 *p;   /* 0x0c */
    UnkQ_020d3db8 *q;   /* 0x10 */
};

typedef void (*MbCb_w48)(u32 type, void *arg);

struct Bss_020d3688 {
    u16 f0;
    u16 f2;
    u8 bssid[6];        /* 0x04 */
    u8 pad0a[0x2c];
    u16 f36;
    u8 pad38[4];
    u16 f3c;
    u16 f3e;
    u32 f40[1];         /* 0x40 */
    u32 f44;
    u8 f48[2];
    u8 f4a;
    u8 f4b;
};

struct Arg_020d3688 {
    u16 apiid;          /* 0x00 */
    u16 errcode;        /* 0x02 */
    u16 f4;             /* 0x04 */
    u16 f6;
    u16 f8;             /* 0x08 */
    u16 fa;             /* 0x0a */
    u16 fc;
    u16 fe;             /* 0x0e */
    Bss_020d3688 *bss[16]; /* 0x10 */
    u16 f50[16];        /* 0x50 */
};

struct UnkStruct_020d3644 {
    u16 h0;
    u16 result;
    u16 state;
};

struct Arg_020d3150 {
    u16 apiid;      /* 0x00 */
    u16 errcode;    /* 0x02 */
    u16 f4;         /* 0x04 */
    u16 f6;
    u16 f8;         /* 0x08 */
    u16 fa;         /* 0x0a */
    u16 fc;
    u16 fe;
    u16 f10;        /* 0x10 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sWmParam_mb_wm[];
extern UnkCtx_021295f0 sWork_mb_wm;
extern u8 sScanParam_mb_wm[];

BOOL MBi_SetNextScanChannel(WMScanExParam *p);
BOOL MBi_IsSendEnabled(void);
void MBi_StartParentSetup(void);
void MBi_CommEnd(s32 p0);
void MBi_ParentCallback(Arg_020d3150 *arg);
void MBi_ChildPortCallback(UnkStruct_020d3644 *p);
void MBi_ChildCallback(Arg_020d3688 *arg);
u32 MBi_GetBeaconPeriodDispersion(void);
int MB_Init(void *work, MBUserInfo *cfg, u32 a2, u32 a3, u32 a4);
BOOL MBi_IsCommSizeValid(u32 a, u32 b, u32 c);
BOOL MB_SetParentCommParam(u16 a, u16 b);
s32 MBi_StartCommon(void);
int MB_StartParentCore(u16 a0);
void MB_StartParentFromIdle(s32 p0);
s32 MBi_CallReset(void);
void MBi_OnReset(void);
s32 MB_EndCore(void);
void MB_EndToIdle(void);
void MB_DisconnectChild(u32 aid);
void MBi_SetMaxScanTime(s32 p0);
s32 MBi_SetMPData(u32 a, u32 b, u32 c, u32 unused, u16 d);
s32 MBi_SendMP(u32 a, u32 b_, u32 c_);
s32 MBi_GetGgid(void);
s32 MBi_GetTgid(void);
u8 MBi_GetAttribute(void);
s32 MBi_IsStarted(void);
void MBi_CheckWmErrcode(u16 id, u16 result);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MB_MB_WM_H */
