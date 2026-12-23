#ifndef LIBS_DWC_UTIL_UTIL_CONFIG_H
#define LIBS_DWC_UTIL_UTIL_CONFIG_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilApSetting DWCUtilApSetting;
typedef struct RakuRakuSettings RakuRakuSettings;
typedef struct UnkBody_w29_f0 UnkBody_w29_f0;
typedef struct UnkCfg_02088ee0 UnkCfg_02088ee0;
typedef struct UnkSlot_w29_100 UnkSlot_w29_100;
typedef struct UnkStruct_02120364 UnkStruct_02120364;

struct DWCUtilApSetting {
    /* 000 */ u8 unk_0[0x40];
    /* 040 */ u8 ssid[0x20];
    /* 060 */ u8 ssidAoss[0x20];  /* SSID of the 40-bit network, AOSS only */
    /* 080 */ u8 wepKey[4][0x10];
    /* 0c0 */ u8 ipAddr[4];  /* 0.0.0.0 = DHCP */
    /* 0c4 */ u8 gateway[4];
    /* 0c8 */ u8 dns1[4];  /* dns1 and dns2 are cleared together (8 bytes) for automatic DNS */
    /* 0cc */ u8 dns2[4];
    /* 0d0 */ u8 netmaskBits;
    /* 0d1 */ u8 wepKeyAoss[4][5];  /* 40-bit keys, AOSS only */
    /* 0e5 */ u8 unk_e5;
    /* 0e6 */ u8 wepMode : 2;  /* DWCUtilWepMode */
    /* 0e6 */ u8 isAsciiKey : 6;  /* 0 = key entered as hexadecimal, 1 = as text */
    /* 0e7 */ u8 status;  /* DWCUtilApStatus */
    /* 0e8 */ u8 unk_e8[7];
    /* 0ef */ u8 usedSlots;  /* pages 0 and 1 only: bit n = slot n is set (n = 0 to 2) */
    /* 0f0 */ u8 consoleId[0xe];  /* pages 0 and 1 only: packed user id and password (DWCi_BACKUPlConvWifiInfo) */
    /* 0fe */ u16 crc;  /* CRC-16 a001h over the first feh bytes */
};

struct RakuRakuSettings {
    /* 000 */ char ssid [0x20];
    /* 020 */ u32 securityType;  /* 0 none, 1/2/3 WEP with 5/13/16 byte keys, 4/5 WPA types; 0207f5a0 accepts only 0 to 3 */
    /* 024 */ u32 keyIndex;  /* 0207f5a0 accepts only 1 */
    /* 028 */ u8 key[4][0x20];
    /* 0a8 */ u8 wpaKey[0x40];
};

struct UnkBody_w29_f0 {
    u8 f0[0xc0];
    u8 fc0[4];
    u8 fc4[4];
    u8 fc8[4];
    u8 fcc[4];
    u8 fd0;
    u8 fd1[0x16];
    u8 fe7;
    u8 fe8[8];
};

struct UnkSlot_w29_100 {
    UnkBody_w29_f0 b;
    union {
        u8 ff0[0x10];
        struct {
            u8 f4f0[4];
            u8 idx;
            u8 f4f5;
            u8 f4f6;
        } c;
    } u;
};

struct UnkStruct_02120364 {
    UnkSlot_w29_100 s[5];
};

struct UnkCfg_02088ee0 {
    u8 f0[6];
    u8 f6[6];
    u8 fc[6];
    u8 f12[6];
    u8 f18[0x21];
    u8 f39[0xe];
    u8 f47[0xe];
    u8 f55[0xe];
    u8 f63[0xe];
    u8 f71[0x20];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kZeroIpAddr_util_config[];
extern u8 data_0210e280[];
extern UnkStruct_02120364 *sWork_util_config;

void DWCUtilConfig_Create(void);
void DWCUtilConfig_Destroy(void);
s32 DWCUtilConfig_GetEdited(void);
void DWCUtilConfig_SetAutoIp(s32 p0);
void DWCUtilConfig_SetAutoDns(s32 p0);
void DWCUtilConfig_SetSsid(s32 p0);
void DWCUtilConfig_SetWepKey(const u8 *key);
void DWCUtilConfig_SetIpAddr(s32 p0);
void DWCUtilConfig_SetNetmask(s32 p0);
void DWCUtilConfig_SetGateway(s32 p0);
void DWCUtilConfig_SetDns1(s32 p0);
void DWCUtilConfig_SetDns2(s32 p0);
void DWCUtilConfig_GetSsid(s32 p0);
void DWCUtilConfig_FormatIpAddr(s32 p0);
void DWCUtilConfig_FormatNetmask(s32 p0);
void DWCUtilConfig_FormatGateway(s32 p0);
void DWCUtilConfig_FormatDns1(s32 p0);
void DWCUtilConfig_FormatDns2(s32 p0);
s32 DWCUtilConfig_GetStatus(s32 p0);
void DWCUtilConfig_BeginEdit(s32 i);
void DWCUtilConfig_Save(void);
void DWCUtilConfig_ImportRakuRaku(const RakuRakuSettings *c);
void DWCUtilConfig_ImportAoss(const UnkCfg_02088ee0 *c);
s32 DWCUtilConfig_GetData(void);
void DWCUtilConfig_EraseSlot(s32 p0);
void DWCUtilConfig_EraseAll(void);
void DWCUtilConfig_WriteSlot(s32 idx);
void DWCUtilConfig_ParseIpAddr(const u8 *src, u8 *dst);
s32 DWCUtilConfig_HexCharToValue(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_CONFIG_H */
