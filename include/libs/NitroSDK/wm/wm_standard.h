#ifndef LIBS_NITROSDK_WM_WM_STANDARD_H
#define LIBS_NITROSDK_WM_WM_STANDARD_H

#include <nitro/types.h>
#include "base.h"

typedef struct WMBssDesc WMBssDesc;
typedef struct WMParentParam WMParentParam;
typedef struct WMScanExParam WMScanExParam;
typedef struct WMStartConnectReq WMStartConnectReq;
typedef struct WMStartScanExReq WMStartScanExReq;

struct WMParentParam {
    /* 000 */ u16 *userGameInfo;
    /* 004 */ u16 userGameInfoLength;
    /* 006 */ u16 pad_6;
    /* 008 */ u32 ggid;
    /* 00c */ u16 tgid;
    /* 00e */ u16 entryFlag;  /* attribute 1 */
    /* 010 */ u16 maxEntry;
    /* 012 */ u16 multiBootFlag;  /* attribute 2 */
    /* 014 */ u16 KS_Flag;  /* attribute 4 */
    /* 016 */ u16 CS_Flag;  /* attribute 8 */
    /* 018 */ u16 beaconPeriod;  /* 200 + 0..19 */
    /* 01a */ u16 rsv1[12];
    /* 032 */ u16 channel;
    /* 034 */ u16 parentMaxSize;
    /* 036 */ u16 childMaxSize;
    /* 038 */ u16 rsv2[4];
};

struct WMStartConnectReq {
    /* 000 */ u16 apiid;
    /* 002 */ u8 pad_2[0x2];
    /* 004 */ WMBssDesc *bssDesc;
    /* 008 */ u8 ssid[24];
    /* 020 */ BOOL powerSave;
    /* 024 */ u16 unk_24;
    /* 026 */ u16 authMode;
};

struct WMStartScanExReq {
    /* 000 */ u16 apiid;
    /* 002 */ u16 channelList;
    /* 004 */ void *scanBuf;
    /* 008 */ u16 scanBufSize;
    /* 00a */ u16 maxChannelTime;
    /* 00c */ u8 bssid[6];
    /* 012 */ u16 scanType;
    /* 014 */ u16 ssidLength;
    /* 016 */ u8 ssid[0x20];
    /* 036 */ u16 ssidMatchLength;
    /* 038 */ u8 unk_38[4];
};

#ifdef __cplusplus
extern "C" {
#endif

void WM_Enable(s32 p0);
s32 WMi_EnableEx(u32 cb, u32 arg);
s32 WM_Disable(s32 p0);
s32 WM_PowerOn(s32 p0);
s32 WM_PowerOff(s32 p0);
void WM_Initialize(s32 p0, s32 p1, s32 p2);
s32 WMi_InitializeEx(u32 a, u32 cb, u32 b, u32 arg);
s32 WM_Reset(s32 p0);
s32 WM_End(s32 p0);
s32 WM_SetParentParameter(u32 cb, WMParentParam *p);
BOOL WmCheckParentParameter(WMParentParam *p);
s32 WMi_StartParentEx(void *cb, u32 arg);
void WM_StartParent(s32 p0);
s32 WM_EndParent(s32 p0);
s32 WM_StartScanEx(void *cb, const WMScanExParam *p);
s32 WM_EndScan(s32 p0);
s32 WM_StartConnectEx(void *cb, u16 *buf, void *data, u32 a, u16 b);
s32 WM_Disconnect(void *cb, u32 ch);
s32 WM_DisconnectChildren(void *cb, u16 mask);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_WM_WM_STANDARD_H */
