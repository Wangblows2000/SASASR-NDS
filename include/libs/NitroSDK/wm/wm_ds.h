#ifndef LIBS_NITROSDK_WM_WM_DS_H
#define LIBS_NITROSDK_WM_WM_DS_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_020df3dc UnkStruct_020df3dc;
typedef struct WMArm9Buf WMArm9Buf;
typedef struct WMDataSet WMDataSet;
typedef struct WMDataSharingInfo WMDataSharingInfo;
typedef struct WMPortRecvCallback WMPortRecvCallback;
typedef struct WMPortSendCallback WMPortSendCallback;
typedef struct WMStatus WMStatus;

struct WMDataSet {
    /* 000 */ u16 aidBitmap;
    /* 002 */ u16 receivedBitmap;
    /* 004 */ u16 data[0xfe];
};

struct WMDataSharingInfo {
    /* 000 */ WMDataSet ds[4];  /* ring */
    /* 800 */ u16 seqNum[4];  /* ffff: nobody connected when it was sent */
    /* 808 */ u16 writeIndex;
    /* 80a */ u16 sendIndex;
    /* 80c */ u16 readIndex;
    /* 80e */ u16 aidBitmap;  /* 0 = ended */
    /* 810 */ u16 dataLength;  /* per station */
    /* 812 */ u16 stationNumber;
    /* 814 */ u16 dataSetLength;  /* dataLength * stationNumber + 4, up to 200 */
    /* 816 */ u16 port;
    /* 818 */ u16 doubleMode;
    /* 81a */ u16 currentSeqNum;
    /* 81c */ u16 state;  /* WMDataSharingState */
    /* 81e */ u16 unk_81e;
};

typedef void (*WMCallbackFunc)(void *arg);

struct WMArm9Buf {
    /* 000 */ void *wm7Buf;
    /* 004 */ WMStatus *status;
    /* 008 */ u32 unk_8;  /* never used here */
    /* 00c */ void *indBuf;  /* name by position in the public struct, not used here */
    /* 010 */ void *fifo7to9;  /* 100 bytes, callbacks from the ARM7 */
    /* 014 */ u16 dmaNo;
    /* 016 */ u16 isScanOnly;  /* set to 0 by WM_Init; non-zero skips the status invalidate */
    /* 018 */ WMCallbackFunc callbackTable[0x2c];  /* by WMApiid */
    /* 0c8 */ WMCallbackFunc indCallback;
    /* 0cc */ WMCallbackFunc portCallback[16];
    /* 10c */ void *portCallbackArg[16];
    /* 14c */ u32 connectedAidBitmap;
    /* 150 */ u16 myAid;
};

struct WMPortRecvCallback {
    /* 000 */ u16 apiid;  /* 00 = 82 */
    /* 002 */ u16 errcode;
    /* 004 */ u16 state;  /* WMStateCode 7, 9, 15, 19, 1a */
    /* 006 */ u16 port;
    /* 008 */ void *recvBuf;
    /* 00c */ u16 *data;
    /* 010 */ u16 length;
    /* 012 */ u16 aid;
    /* 014 */ u8 macAddress[6];
    /* 01a */ u16 seqNo;  /* ffff when there is none */
    /* 01c */ void *arg;
    /* 020 */ u16 myAid;
    /* 022 */ u16 connectedAidBitmap;
    /* 024 */ u8 ssid[24];
    /* 03c */ u16 reason;
    /* 03e */ u16 unk_3e;
    /* 040 */ u16 maxSendDataSize;
    /* 042 */ u16 maxRecvDataSize;
};

struct WMPortSendCallback {
    /* 000 */ u16 apiid;  /* 81, changed to f before the callback */
    /* 002 */ u16 errcode;
    /* 004 */ u8 unk_4[6];
    /* 00a */ u16 port;
    /* 00c */ u8 unk_c[0xe];
    /* 01a */ u16 seqNo;
    /* 01c */ WMCallbackFunc callback;
    /* 020 */ void *arg;
};

struct UnkStruct_020df3dc {
    u16 buf[4][0x100];  /* 0x000 */
    u16 slotAid[4];     /* 0x800 */
    u16 cur;            /* 0x808 */
    u16 f80a;           /* 0x80a */
    u16 f80c;           /* 0x80c */
    u16 aidBits;        /* 0x80e */
    u16 size;           /* 0x810 */
    u16 count;          /* 0x812 */
    u16 total;          /* 0x814 */
    u16 port;           /* 0x816 */
    u16 dbl;            /* 0x818 */
    u16 f81a;           /* 0x81a */
    u16 state;          /* 0x81c */
    u16 f81e;           /* 0x81e */
};

#ifdef __cplusplus
extern "C" {
#endif

s32 WM_StartDataSharing(UnkStruct_020df3dc *ctx, u16 port, u16 aidBits, u16 size, BOOL dbl);
s32 WM_EndDataSharing(s32 p0);
s32 WM_StepDataSharing(UnkStruct_020df3dc *ctx, const void *send, void *recv);
void WmDataSharingSetDataCallback(WMPortSendCallback *a);
void WmDataSharingReceiveCallback_Parent(WMPortRecvCallback *a);
void WmDataSharingReceiveCallback_Child(WMPortRecvCallback *a);
void WmDataSharingReceiveData(WMDataSharingInfo *c, u32 aid, const void *src);
void WmDataSharingSendDataSet(WMDataSharingInfo *c, u32 flag);
void *WM_GetSharedDataAddress(void *c, WMDataSet *b, u32 aid);
s32 WmGetSharedDataAddress(s32 p0, s32 p1, s32 p2, s32 p3);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WM_WM_DS_H */
