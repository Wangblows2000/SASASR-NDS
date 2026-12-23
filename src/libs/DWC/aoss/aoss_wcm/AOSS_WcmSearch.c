// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 *f10;
    u8 *f14;
    u32 f18;
} UnkStruct_0211eca0;

extern UnkStruct_0211eca0 sAossWcm;
extern u8 sAossBssid[];
extern u8 WCM_Bssid_Any[];
extern u8 sAossSsid[];
extern u8 WCM_Essid_Any[];

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void MI_CpuFill8(void *dst, s32 v, u32 n);
s32 WCM_SearchAsync(u8 *a, u8 *b, u32 c);
BOOL AOSS_WcmReturnToIdle(void);

BOOL AOSS_WcmSearch(u8 *bssid, u8 *ssid, s32 len, u32 d) {
    u32 e;
    s32 i;
    e = OS_DisableInterrupts();
    sAossWcm.f4 = d;
    if (bssid != NULL) {
        for (i = 0; i < 6; i++) {
            sAossBssid[i] = *bssid++;
        }
        sAossWcm.f10 = sAossBssid;
    } else {
        MI_CpuFill8(sAossBssid, 0xff, 6);
        sAossWcm.f10 = WCM_Bssid_Any;
    }
    if (ssid != NULL && len > 0 && len <= 0x20) {
        for (i = 0; i < len; i++) {
            sAossSsid[i] = *ssid++;
        }
        for (; i < 0x20; i++) {
            sAossSsid[i] = 0;
        }
        sAossWcm.f14 = sAossSsid;
    } else {
        MI_CpuFill8(sAossSsid, 0xff, 0x20);
        sAossWcm.f14 = WCM_Essid_Any;
    }
    if (sAossWcm.f18 == 3) {
        if (WCM_SearchAsync(sAossWcm.f10, sAossWcm.f14, sAossWcm.f4) == 3) {
            sAossWcm.f18 = 6;
            OS_RestoreInterrupts(e);
            return TRUE;
        }
    } else if (AOSS_WcmReturnToIdle() == 1) {
        sAossWcm.f18 = 6;
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    OS_RestoreInterrupts(e);
    return FALSE;
}

#pragma thumb reset
