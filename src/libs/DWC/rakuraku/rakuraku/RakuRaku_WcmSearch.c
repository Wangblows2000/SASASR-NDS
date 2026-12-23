// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x2c];
    u32 f2c;
    u8 pad30[0x14];
    u8 *f44;
    u8 *f48;
    u8 pad4c[0x14];
    u32 f60;
} UnkStruct_0211ecf0;

extern UnkStruct_0211ecf0 sRakuRaku;
extern u8 sRakuRakuBssid[];
extern u8 WCM_Bssid_Any[];
extern u8 sRakuRakuSsid[];
extern u8 WCM_Essid_Any[];

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void MI_CpuFill8(void *dst, s32 v, u32 n);
s32 WCM_SearchAsync(u8 *a, u8 *b, u32 c);
BOOL RakuRaku_WcmReturnToIdle(void);

BOOL RakuRaku_WcmSearch(u8 *bssid, u8 *ssid, s32 len, u32 d) {
    u32 e;
    s32 i;
    e = OS_DisableInterrupts();
    sRakuRaku.f60 = d;
    sRakuRaku.f44 = sRakuRakuBssid;
    if (bssid != NULL) {
        for (i = 0; i < 6; i++) {
            sRakuRakuBssid[i] = *bssid++;
        }
    } else {
        MI_CpuFill8(sRakuRakuBssid, 0xff, 6);
        sRakuRaku.f44 = WCM_Bssid_Any;
    }
    sRakuRaku.f48 = sRakuRakuSsid;
    if (ssid != NULL && len > 0 && len < 0x20) {
        for (i = 0; i < len; i++) {
            sRakuRakuSsid[i] = *ssid++;
        }
        for (; i < 0x20; i++) {
            sRakuRakuSsid[i] = 0;
        }
    } else {
        MI_CpuFill8(sRakuRakuSsid, 0xff, 0x20);
        sRakuRaku.f48 = WCM_Essid_Any;
    }
    if (sRakuRaku.f2c == 3) {
        if (WCM_SearchAsync(sRakuRakuBssid, sRakuRaku.f48, sRakuRaku.f60) == 3) {
            sRakuRaku.f2c = 6;
            OS_RestoreInterrupts(e);
            return TRUE;
        }
    } else if (RakuRaku_WcmReturnToIdle() == 1) {
        sRakuRaku.f2c = 6;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
