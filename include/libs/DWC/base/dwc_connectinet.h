#ifndef LIBS_DWC_BASE_DWC_CONNECTINET_H
#define LIBS_DWC_BASE_DWC_CONNECTINET_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/ac/ac_main.h"

typedef struct DWCApInfo DWCApInfo;
typedef struct DWCInetControl DWCInetControl;
typedef struct DWCiInet DWCiInet;
typedef struct SpotAp SpotAp;

struct DWCApInfo {
    /* 000 */ s32 apType;  /* DWCApInfoType */
    /* 004 */ s32 areaCode;  /* digit 0 to 9 of the spot information, ff = none */
    /* 008 */ s32 wepMode;
    /* 00c */ char spotInfo [10];  /* 9 characters */
    /* 016 */ u8 ssid[0x21];  /* only for user settings */
    /* 037 */ u8 bssid[6];
    /* 03d */ u8 pad_3d[3];
};

struct SpotAp {
    /* 000 */ u8 ssid[0x20];
    /* 020 */ u8 wepKey[0x20];
    /* 040 */ u32 wepMode;
    /* 044 */ u16 unk_44;
    /* 046 */ u8 spotInfo[10];
};

struct DWCInetControl {
    /* 000 */ s32 acResult;  /* last result of DWC_AC_Process: 0 running, 1 or 2 connected, -1 failed */
    /* 004 */ u16 state;  /* DWCConnectInetState */
    /* 006 */ u16 isOnline;  /* cleared when WCM leaves the connected phase */
    /* 008 */ u16 dmaNo;
    /* 00a */ u16 powerMode;  /* always 1 = no power save */
    /* 00c */ u32 unk_0c;  /* to DWCACConfig.unk_0c; checked by 0206f414 after a restart. Range 10c0..ffff: TCP receive window? */
    /* 010 */ u8 unk_10;  /* to DWCACConfig.unk_10; kept over a restart */
    /* 011 */ u8 isLastAttempt;  /* the result is final, no spot scan will follow */
    /* 012 */ u8 pad_12[2];
    /* 014 */ s32 spotStep;  /* SpotStep */
    /* 018 */ SpotAp spotAp;
};

#ifdef __cplusplus
extern "C" {
#endif

extern DWCiInet sInet_dwc_connectinet;

void DWC_InitInetEx(u8 *p0, s32 p1, s32 p2, s32 p3);
s32 func_0206f414(s32 code);
void DWC_ConnectInetAsync(void);
void DWCi_ConnectInetSpecifyAp(const u8 *name, void *b, s32 c, s32 d, const void *key, s32 mode);
s32 DWC_CheckInet(void);
void DWC_ProcessInet(void);
s32 DWC_GetInetStatus(void);
void DWC_CleanupInet(void);
BOOL DWC_CleanupInetAsync(void);
s32 DWCi_IsInetDisconnected(void);
void DWC_GetLinkLevel(void);
BOOL DWC_GetApInfo(DWCApInfo *p);
BOOL DWC_UpdateConnection(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_BASE_DWC_CONNECTINET_H */
