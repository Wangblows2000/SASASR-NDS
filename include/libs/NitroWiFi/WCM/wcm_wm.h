#ifndef LIBS_NITROWIFI_WCM_WCM_WM_H
#define LIBS_NITROWIFI_WCM_WCM_WM_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkBody_020b6894 UnkBody_020b6894;
typedef struct UnkEv_020b62a8 UnkEv_020b62a8;
typedef struct UnkEv_020b6488 UnkEv_020b6488;
typedef struct UnkEv_020b6a0c UnkEv_020b6a0c;
typedef struct UnkMsg_020b6894 UnkMsg_020b6894;
typedef struct W68Ev2 W68Ev2;
typedef struct WMStartConnectCallback WMStartConnectCallback;

#define WCM_WORK_SIZE       0x2300

struct WMStartConnectCallback {
    /* 000 */ u16 apiid;
    /* 002 */ u16 errcode;
    /* 004 */ u16 unk_4;
    /* 006 */ u16 unk_6;
    /* 008 */ u16 state;  /* 6 start, 7 connected, 8 and 9 lost, 1a disconnected by own request */
    /* 00a */ u16 aid;
    /* 00c */ u16 reason;
    /* 00e */ u16 statusCode;
};

struct UnkEv_020b6a0c {
    u16 f0;
    u16 kind;
};

struct UnkEv_020b62a8 {
    u16 code;
    u16 kind;
};

struct W68Ev2 {
    u16 f0;
    u16 kind;
};

struct UnkEv_020b6488 {
    u16 f0;
    u16 kind;
    u16 f4;
    u16 f6;
    u16 code;
    u16 fa;
    u16 fc;
    u16 count;
    u32 f10[16];
    u16 f50[16];
};

struct UnkBody_020b6894 {
    u8 pad0[6];
    u16 f6;
    u8 pad8[0xe - 8];
    u16 fe;
    u8 pad10[0x18 - 0x10];
    u8 f18[6];
    u8 f1e[0x2c - 0x1e];
    u8 f2c[4];
};

struct UnkMsg_020b6894 {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    UnkBody_020b6894 *f8;
};

#ifdef __cplusplus
extern "C" {
#endif

int WcmWmStartup(void);
int WcmWmCleanup(void);
int WcmWmBeginSearch(void *a, void *b, void *c);
int WcmWmConnect(void);
int WcmWmDisconnect(void);
int WcmWmTerminate(void);
int WcmWmSendDCFData(void *a, void *b, int c, int d);
u16 WcmWmGetAllowedChannel(void);
void WcmWmReset(void);
void WcmWmcbIndication(u16 *m);
void WcmWmcbCommon(UnkEv_020b62a8 *e);
void WcmWmcbScanEx(UnkEv_020b6488 *e);
void WcmWmcbEndScan(u16 *m);
void WcmWmcbConnect(WMStartConnectCallback *e);
void WcmWmcbDisconnect(u16 *m);
void WcmWmcbStartDCF(UnkMsg_020b6894 *m);
void WcmWmcbEndDCF(W68Ev2 *e);
void WcmWcmbReset(UnkEv_020b6a0c *e);
void WcmEditScanExParam(const u8 *bssid, const u8 *ssid, void *cb);
void WcmCpsifWmCallback(u8 *p0);
void WcmCpsifWmAsyncCallback(u16 *r);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_WCM_WCM_WM_H */
