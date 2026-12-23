#ifndef LIBS_DWC_WDS_WDS_H
#define LIBS_DWC_WDS_WDS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/mb/mb_wm.h"

typedef struct UnkOut_0206e104 UnkOut_0206e104;
typedef struct UnkOut_0206e170 UnkOut_0206e170;
typedef struct WMScanExParam WMScanExParam;
typedef struct WdsApEntry WdsApEntry;
typedef struct WdsWork WdsWork;

#define WDS_ENTRY_MAX   16

typedef enum WdsState {
    WDS_STATE_READY = 0,
    WDS_STATE_SCANNING = 1,
    WDS_STATE_SCANNED = 2,
    WDS_STATE_ENDING = 3
} WdsState;

struct WdsApEntry {
    /* 000 */ u8 ssid[0x20];
    /* 020 */ u8 spotInfo[0x24];  /* first 10 characters: area digit and spot name, checked to be printable */
    /* 044 */ u8 wepKey[0x20];
    /* 064 */ u8 unk_64;
    /* 065 */ u8 wepMode;  /* accepted if <= 3 */
    /* 066 */ u8 flags;  /* bit 1 must be set for use by this library */
    /* 067 */ u8 unk_67[5];
    /* 06c */ u16 unk_6c;  /* copied to SpotAp.unk_44, then passed on but never used */
    /* 06e */ u16 crc;  /* CRC-16 (poly a001) of the first 6e bytes; 0 = not checked */
};

struct WdsWork {
    /* 000 */ u8 wmWork[0xf00];
    /* f00 */ u8 scanBuf[0x400];
    /* 1300 */ WMScanExParam scanParam;
    /* 1344 */ void (*callback)(void *arg);  /* user callback of WDS_StartScan */
    /* 1348 */ WdsApEntry entries[WDS_ENTRY_MAX];
    /* 1a48 */ u16 rssi[WDS_ENTRY_MAX];
    /* 1a68 */ u16 tgid[WDS_ENTRY_MAX];
    /* 1a88 */ s32 entryCount;  /* at most 16 */
    /* 1a8c */ s32 writeIndex;  /* ring index */
    /* 1a90 */ s32 state;  /* WdsState */
    /* 1a94 */ u16 crc;
    /* 1a96 */ u16 crcTable[0x100];
    /* 1c96 */ u8 rc4[0x104];  /* {u8 i, j, pad[2], s[256]} */
    /* 1d9a */ u8 pad_1d9a[6];
};

struct UnkOut_0206e170 {
    u32 f0;
    u8 d[0x74];
};

struct UnkOut_0206e104 {
    u32 f0;
    u16 link;
    u8 d[0x70];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kBeaconKeyPrefix_wds[];
extern WdsWork *sWork_wds;

s32 WDSi_ConvertRssi(s32 p0);
void WDSi_ScanCallback(void *arg);
s32 WDS_GetWorkAreaSize(void);
s32 WDS_Initialize(WdsWork *w, void *cb, void *arg);
s32 WDS_End(s32 p0);
s32 WDS_StartScan(void *cb);
s32 WDS_EndScan(s32 p0);
s32 WDS_GetApInfoByIndex(s32 idx, UnkOut_0206e104 *out);
s32 WDS_GetApInfoAll(UnkOut_0206e170 *out);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_WDS_WDS_H */
