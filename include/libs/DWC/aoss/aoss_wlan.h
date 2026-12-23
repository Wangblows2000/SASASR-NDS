#ifndef LIBS_DWC_AOSS_AOSS_WLAN_H
#define LIBS_DWC_AOSS_AOSS_WLAN_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/rakuraku/rakuraku.h"

typedef struct AossApEntry AossApEntry;
typedef struct AossDriver AossDriver;
typedef struct AossRate AossRate;
typedef struct UnkStruct_0207800c UnkStruct_0207800c;
typedef struct UnkStruct_02078184 UnkStruct_02078184;
typedef struct UnkStruct_0211eb80 UnkStruct_0211eb80;
typedef struct UnkStruct_0211ec40 UnkStruct_0211ec40;
typedef struct WMBssDesc WMBssDesc;

#define AOSS_SSID            "ESSID-AOSS"     /* setup network of the access point */
#define AOSS_KEY             "MELCO"          /* its WEP key and the key of the id scrambling */
#define AOSS_PORT            0x5790           /* UDP, both sides */
#define AOSS_SETUP_AP_ADDR   0xc0a80b01       /* 192.168.11.1 */
#define AOSS_SETUP_OWN_ADDR  0xc0a80b65       /* 192.168.11.101 */
#define AOSS_SETUP_NETMASK   0xffffff00
#define AOSS_PROTOCOL        0x11             /* AossPacketHeader.protocol */
#define AOSS_WORK_SIZE       0x5f8
#define AOSS_PACKET_MAX      0x5dc

struct AossApEntry {
    /* 000 */ u32 ssidLength;
    /* 004 */ u8 ssid[0x20];
    /* 024 */ u32 channel;
    /* 028 */ u8 unk_28[8];  /* not written */
    /* 030 */ u8 bssid[6];
    /* 036 */ u8 pad_36[2];
    /* 038 */ u32 rateCount;
    /* 03c */ u8 rates[0x10];  /* up to 12, rate | RATE_BASIC */
    /* 04c */ u32 beaconPeriod;
    /* 050 */ u32 bssType;  /* 1 infrastructure, 2 ad hoc, 0 other */
};

struct AossDriver {
    /* 000 */ void *(*alloc)(u32 size);
    /* 004 */ void (*progressCallback)(s32 state);  /* called by 0207835c if set; no writer found */
    /* 008 */ void *workBuffer;  /* 5890 bytes for AOSS_WcmStartup */
    /* 00c */ void (*free)(void *p);  /* read through data_0211eb4c in seg30 */
};

struct UnkStruct_02078184 {
    u32 len;
    u8 ssid[0x20];
    u32 f24;
    u32 keylen;
    u8 key[0x20];
};

struct UnkStruct_0211ec40 {
    u8 type;
    u8 idx;
    u8 key[4][0x14];
    u8 rest[0xe];
};

struct UnkStruct_0211eb80 {
    u8 pad[0xa];
    u16 n;
    u8 rest[0xb4];
};

struct UnkStruct_0207800c {
    s32 count;
    AossApEntry ent[1];
};

#ifdef __cplusplus
extern "C" {
#endif

extern AossRate kAossRates[];
extern u8 sAossDriver[];
extern u8 sAossMessages[];
extern u8 sAossMessageQueue[];
extern UnkStruct_0211eb80 sAossBssDesc;
extern UnkStruct_0211ec40 sAossWepDesc;

void AOSS_ConvertBssDesc(WMBssDesc *s, AossApEntry *d);
void AOSS_SetBssDescSsid(u8 *p0, u8 *p1);
void AOSS_FillConnection(u8 *p0, s32 p1, s32 p2);
void AOSS_OnWcmMessage(s32 p0);
void AOSS_OnAlarm(s32 p0);
s32 AOSS_Init(void *(*alloc)(u32), void (*freefn)(void *));
s32 AOSS_Shutdown(void);
s32 AOSS_Disconnect(void);
s32 AOSS_ScanAccessPoints(UnkStruct_0207800c **out);
s32 AOSS_Connect(UnkStruct_02078184 *p, void *out);
void AOSS_Sleep(void);
s32 AOSS_CallProgressCallback(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AOSS_AOSS_WLAN_H */
