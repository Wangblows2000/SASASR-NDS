#ifndef LIBS_DWC_AC_AC_CALLBACK_H
#define LIBS_DWC_AC_AC_CALLBACK_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct DWCiAcSearch DWCiAcSearch;
typedef struct DWCiApSetting DWCiApSetting;
typedef struct FoundAp FoundAp;
typedef struct SearchEntry SearchEntry;
typedef struct UnkBss_0206e43c UnkBss_0206e43c;
typedef struct UnkBss_0206e614 UnkBss_0206e614;
typedef struct UnkCtx_0206e3c4 UnkCtx_0206e3c4;
typedef struct UnkCtx_0206e43c UnkCtx_0206e43c;
typedef struct UnkCtx_0206e614 UnkCtx_0206e614;
typedef struct UnkSlot_0206e3c4 UnkSlot_0206e3c4;
typedef struct UnkStruct_0206e780 UnkStruct_0206e780;
typedef struct WCMWepDesc WCMWepDesc;
typedef struct WMBssDesc WMBssDesc;

struct DWCiApSetting {
    /* 000 */ u8 unk_00[0x40];
    /* 040 */ u8 ssid[0x20];
    /* 060 */ u8 ssidAoss[0x20];  /* second SSID, used when status is 1 */
    /* 080 */ u8 wepKey[4][0x10];  /* only key 0 is used */
    /* 0c0 */ u8 ipAddr[4];  /* first byte 0 = DHCP */
    /* 0c4 */ u8 gateway[4];
    /* 0c8 */ u8 dns1[4];
    /* 0cc */ u8 dns2[4];
    /* 0d0 */ u8 netmaskBits;
    /* 0d1 */ u8 wepKeyAoss[0x15];  /* first 5 bytes are the key of ssidAoss */
    /* 0e6 */ u8 wepMode : 2;  /* WepMode */
    /* 0e6 */ u8 unk_e6_2 : 6;
    /* 0e7 */ u8 status;  /* 0 = normal, 1 = AOSS, ff = not set */
    /* 0e8 */ u8 unk_e8[0x18];
};

struct SearchEntry {
    /* 000 */ u8 isFound : 4;  /* set in the hidden search: go on with the next entry */
    /* 000 */ u8 isDuplicate : 4;  /* same SSID as the AP, use this setting in a later attempt */
    /* 001 */ u8 apType;  /* DWCiApType */
    /* 002 */ u8 unk_02;
    /* 003 */ u8 ssidLength;  /* 0 = end of the list */
    /* 004 */ u8 ssid[0x20];
};

struct FoundAp {
    /* 000 */ u8 result;  /* ApResult */
    /* 001 */ u8 apType;  /* DWCiApType */
    /* 002 */ u8 level;
    /* 003 */ u8 heardChannel : 7;  /* channel index of the search, can differ from the channel of the AP */
    /* 003 */ u8 isDirectedDone : 1;
};

struct WMBssDesc {
    /* 000 */ u16 length;
    /* 002 */ u16 rssi;  /* raw; bit 1 clear means (value >> 2) + 25, see WDSi_ConvertRssi */
    /* 004 */ u8 bssid[6];
    /* 00a */ u16 ssidLength;  /* 0 = hidden SSID; 20 = checked for USB / shop SSID; 8 = checked for FREESPOT */
    /* 00c */ u8 ssid[0x20];
    /* 02c */ u16 capaInfo;  /* bit 4 = privacy (WEP) */
    /* 02e */ u16 rateSetBasic;  /* 2e to 35 not read here, names from seg48/types.h */
    /* 030 */ u16 rateSetSupport;
    /* 032 */ u16 beaconPeriod;
    /* 034 */ u16 dtimPeriod;
    /* 036 */ u16 channel;  /* 1 to 13 */
    /* 038 */ u16 cfpPeriod;
    /* 03a */ u16 cfpMaxDuration;
    /* 03c */ u16 gameInfoLength;  /* SDK; WCM connect refuses a descriptor with a value other than 0 (seg48) */
    /* 03e */ u16 otherElementCount;
    /* 040 */ u8 elements[0x80];  /* WMGameInfo for DS beacons, else information elements */
};

struct DWCiAcSearch {
    /* 000 */ DWCiApSetting settings[3];
    /* 300 */ SearchEntry entries[9];
    /* 444 */ FoundAp aps[11];  /* sorted by level; 10 is the place for a new one */
    /* 470 */ WMBssDesc bss[11];  /* parallel to aps */
    /* cb0 */ u64 startTick;  /* start of the current search step or of the address wait */
    /* cb8 */ WCMWepDesc wep;
    /* d0a */ u8 dmaNo;
    /* d0b */ u8 powerMode : 2;
    /* d0b */ u8 isSharedKey : 2;
    /* d0b */ u8 passCount : 4;  /* 1 after the second search over the odd channels has started */
    /* d0c */ u8 apSelect : 4;  /* ApSelect */
    /* d0c */ u8 skipNetcheck : 1;
    /* d0c */ u8 requireGoodLevel : 1;  /* level must be at least 14; also converts the raw rssi */
    /* d0c */ u8 hasDuplicate : 1;  /* further settings with the same SSID are waiting */
    /* d0c */ u8 unk_d0c_7 : 1;  /* never set; goes with the stub 0206e368 */
    /* d0d */ u8 apType;  /* DWCiApType of the current AP */
    /* d0e */ u8 returnState;  /* search state to continue after a failed connection */
    /* d0f */ u8 entryIndex;  /* directed search: AP, hidden search: SSID */
    /* d10 */ u8 entryCount;
    /* d11 */ s8 channelIndex;  /* channel - 1, -1 = end */
    /* d12 */ u8 apCount;  /* at most 10 */
    /* d13 */ u8 currentAp;
    /* d14 */ u8 authFailure;  /* AuthFailure */
    /* d15 */ u8 retryCount;  /* connection attempts; in the hidden search the number of the channel bit */
    /* d16 */ u16 hiddenChannels;  /* bit n = channel index n */
    /* d18 */ u32 unk_d18;  /* config +c, never read */
    /* d1c */ u8 unk_d1c;  /* config +10, never read */
    /* d1d */ u8 pad_d1d[0x1];
    /* d1e */ u16 maxChannel;
    /* d20 */ u16 unk_d20;
    /* d22 */ u16 broadcastTimeout;  /* 300 ms */
    /* d24 */ u16 directedTimeout;  /* 150 ms */
    /* d26 */ u16 pad_d26;
};

struct UnkSlot_0206e3c4 {
    u8 f0;
    u8 id;
    u8 f2;
    u8 f3;
};

struct UnkCtx_0206e3c4 {
    u8 pad0[0x444];
    UnkSlot_0206e3c4 slot[11];
    WMBssDesc bss[11];
    u8 padcb0[0x62];
    u8 count;
};

struct UnkBss_0206e43c {
    u8 pad0[4];
    u8 mac[6];
    u16 len;
    u8 ssid[0x20];
    u8 pad2c[0x94];
};

struct UnkCtx_0206e43c {
    u8 pad0[0x444];
    FoundAp slot[11];
    UnkBss_0206e43c bss[11];
    u8 padcb0[0x62];
    u8 count;
};

struct UnkBss_0206e614 {
    u8 pad[0xc0];
};

struct UnkCtx_0206e614 {
    u8 pad0[0x444];
    FoundAp slot[11];
    UnkBss_0206e614 bss[11];
    u8 padcb0[0x5c];
    u8 b0 : 7;
    u8 flag : 1;
};

struct UnkStruct_0206e780 {
    s16 type;
    s16 flag;
    u32 arg;
    s32 code;
};

#ifdef __cplusplus
extern "C" {
#endif

void DWCi_AC_OnFoundAp(WMBssDesc *o);
s32 DWCi_AC_GetNintendoApType(WMBssDesc *b);
s32 DWCi_AC_unk_0206e368(void);
s32 DWCi_AC_MatchSsidList(WMBssDesc *b, s32 n, SearchEntry *tab);
s32 DWCi_AC_MatchFoundAp(WMBssDesc *b, UnkCtx_0206e3c4 *c);
s32 DWCi_AC_RegisterFoundAp(int id, UnkBss_0206e43c *b, u8 v, UnkCtx_0206e43c *c);
void DWCi_AC_AddFoundAp(u8 id, WMBssDesc *b, u8 v, DWCiAcSearch *c);
void DWCi_AC_UpdateFoundAp(s32 idx, WMBssDesc *b, u8 v, DWCiAcSearch *c);
void DWCi_AC_SortFoundAps(int idx, UnkCtx_0206e614 *c);
void DWCi_AC_WcmCallback(UnkStruct_0206e780 *ev);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_AC_AC_CALLBACK_H */
