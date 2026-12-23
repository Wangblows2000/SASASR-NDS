#ifndef LIBS_NITROWIFI_WCM_WCM_SYSTEM_H
#define LIBS_NITROWIFI_WCM_WCM_SYSTEM_H

#include <nitro/types.h>
#include "base.h"

typedef struct W39Ctx W39Ctx;
typedef struct WCMConfig WCMConfig;
typedef struct WCMNotify WCMNotify;
typedef struct WCMWepDesc WCMWepDesc;

#define WCM_SEARCH_OPTION   0x30bffe      /* used for every search: SCAN_VALID | SCAN_ACTIVE | CHANNEL_VALID | CHANNEL_MASK */

struct WCMWepDesc {
    /* 000 */ u8 mode;  /* 0 none, 1..3 WEP modes, > 3 other key types (copies keyLength bytes) */
    /* 001 */ u8 keyLength;  /* must be < 4 for mode <= 3 */
    /* 002 */ u8 key[0x50];
};

struct WCMConfig {
    /* 000 */ u32 dmaNo;  /* & 3, argument of WM_Init; 3 when no config is given */
    /* 004 */ void *apListBuf;  /* rounded up to 4 by WcmConfigure */
    /* 008 */ u32 apListBufSize;  /* 0 or > 0xc */
    /* 00c */ u32 apListMode;  /* 1: when the list is full, reuse the oldest entry */
};

struct WCMNotify {
    /* 000 */ s16 event;  /* WCMEvent */
    /* 002 */ s16 result;  /* WCMResult */
    /* 004 */ void *param0;  /* connect: WMBssDesc *; search: found WMBssDesc * or scan count */
    /* 008 */ void *param1;  /* WM code or callback argument */
    /* 00c */ s32 param2;  /* source line of the notify call */
};

struct W39Ctx {
    u8 pad0[0x1294];
    u8 alarm[0x12c0 - 0x1294];
    u32 f12c0;
    u32 f12c4;
    u32 f12c8;
    u32 f12cc;
    void (*cb)(void *arg);
    u32 f12d4;
    u16 f12d8;
    u16 f12da;
    u8 f12dc;
    u8 f12dd;
    u8 state;
    u8 f12df;
    u8 f12e0[4];
    u8 f12e4[6];
    u16 f12ea;
    u8 f12ec[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 wcmw[];

void WCM_Init(s32 p0, s32 p1);
int WCMi_Init(W39Ctx *buf, int size, u8 id);
s32 WCM_Finish(void);
s32 WcmGetWorkSize(u8 *p0, s32 p1);
int WCM_StartupAsync(void *a, void *b);
int WCM_CleanupAsync(void);
s32 WCM_SearchAsync(s32 p0, s32 p1, s32 p2);
s32 WCM_BeginSearchAsync(s32 p0, s32 p1, s32 p2);
int WCM_EndSearchAsync(void);
int WCM_ConnectAsync(u16 *cfg, WCMWepDesc *key, void *cb);
int WCM_DisconnectAsync(void);
int WCM_TerminateAsync(void);
s32 WCM_GetPhase(void);
u32 WCM_UpdateOption(u32 flags);
s32 WCM_GetAllowedChannel(void);
s32 WCMi_GetSystemWork(void);
void WcmConfigure(WCMConfig *c, void (*cb)(void *));
void WcmInitOption(void);
u16 WcmGetNextScanChannel(int base);
void WcmNotify(s32 p0, s32 p1, s32 p2, s32 p3);
void WcmNotifyEx(u16 a, u16 b, u32 c, u32 d, u32 e);
void WcmSetPhase(int st);
void WCMi_ResetKeepAliveAlarm(void);
void WcmKeepAliveAlarm(void);
s32 WcmGetDefaultDevice(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROWIFI_WCM_WCM_SYSTEM_H */
